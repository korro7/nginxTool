param(
    [string]$BuildDir = "build-release-win",
    [string]$PackageDir = "dist\windows",
    [string]$PackageName = "nginx-tools-windows-x64",
    [string]$QtRoot = "",
    [string]$VcVars = "",
    [string]$Generator = "NMake Makefiles",
    [switch]$SkipTests
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
$buildPath = Join-Path $repoRoot $BuildDir
$packagePath = Join-Path $repoRoot $PackageDir
$stagePath = Join-Path $packagePath "nginx-tools"
$zipPath = Join-Path $packagePath ($PackageName + ".zip")
$appOutputDir = Join-Path $buildPath "src\app"

function Resolve-QtRoot {
    param([string]$PreferredRoot)

    $candidates = @()
    if ($PreferredRoot) { $candidates += $PreferredRoot }
    if ($env:QT_ROOT) { $candidates += $env:QT_ROOT }

    if ($env:Qt5_DIR) {
        $qtDir = $env:Qt5_DIR
        $candidates += (Split-Path -Parent (Split-Path -Parent (Split-Path -Parent $qtDir)))
    }

    $candidates += @(
        "C:\Qt\Qt5.12.0\5.12.0\msvc2017_64",
        "C:\Qt\5.15.2\msvc2019_64"
    )

    foreach ($root in $candidates | Select-Object -Unique) {
        if (!$root) { continue }
        $windeployqtPath = Join-Path $root "bin\windeployqt.exe"
        $qtCmakePath = Join-Path $root "lib\cmake\Qt5"
        if ((Test-Path $windeployqtPath) -and (Test-Path $qtCmakePath)) {
            return (Resolve-Path $root).Path
        }
    }

    throw "Missing Qt runtime. Set -QtRoot or env:QT_ROOT to a Qt desktop installation."
}

function Resolve-VcVars {
    param([string]$PreferredPath)

    $candidates = @()
    if ($PreferredPath) { $candidates += $PreferredPath }
    if ($env:VCVARS64) { $candidates += $env:VCVARS64 }

    $candidates += @(
        "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat",
        "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat",
        "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat",
        "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
    )

    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vswhere) {
        $installPath = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if ($LASTEXITCODE -eq 0 -and $installPath) {
            $candidates = @((Join-Path $installPath "VC\Auxiliary\Build\vcvars64.bat")) + $candidates
        }
    }

    foreach ($candidate in $candidates | Select-Object -Unique) {
        if ($candidate -and (Test-Path $candidate)) {
            return (Resolve-Path $candidate).Path
        }
    }

    throw "Missing vcvars64.bat. Set -VcVars or env:VCVARS64 to a valid Visual Studio toolchain path."
}

function Resolve-MsvcRuntimeDir {
    param([string]$VcVarsPath)

    $installRoot = Split-Path -Parent (Split-Path -Parent (Split-Path -Parent $VcVarsPath))
    $redistRoot = Join-Path $installRoot "Redist\MSVC"
    if (!(Test-Path $redistRoot)) {
        throw "Missing MSVC runtime directory under $redistRoot"
    }

    $runtimeDir = Get-ChildItem $redistRoot -Directory -ErrorAction Stop |
        Sort-Object Name -Descending |
        ForEach-Object { Join-Path $_.FullName "x64\Microsoft.VC143.CRT" } |
        Where-Object { Test-Path $_ } |
        Select-Object -First 1

    if (-not $runtimeDir) {
        throw "Missing x64 MSVC CRT under $redistRoot"
    }

    return $runtimeDir
}

$QtRoot = Resolve-QtRoot -PreferredRoot $QtRoot
$qtBin = Join-Path $QtRoot "bin"
$qtCmake = Join-Path $QtRoot "lib\cmake\Qt5"
$windeployqt = Join-Path $qtBin "windeployqt.exe"
$vcvars = Resolve-VcVars -PreferredPath $VcVars
$msvcRuntimeDir = Resolve-MsvcRuntimeDir -VcVarsPath $vcvars

New-Item -ItemType Directory -Force -Path $packagePath | Out-Null
if (Test-Path $stagePath) {
    Remove-Item -Recurse -Force $stagePath
}

$configure = @"
call "$vcvars"
set PATH=$qtBin;%PATH%
cmake -S "$repoRoot" -B "$buildPath" -G "$Generator" -DCMAKE_BUILD_TYPE=Release -DQt5_DIR="$qtCmake" -DBUILD_TESTS=ON
"@
cmd /c $configure
if ($LASTEXITCODE -ne 0) { throw "CMake configure failed." }

$build = @"
call "$vcvars"
set PATH=$qtBin;%PATH%
cmake --build "$buildPath"
"@
cmd /c $build
if ($LASTEXITCODE -ne 0) { throw "Build failed." }

if (-not $SkipTests) {
    $tests = @"
call "$vcvars"
set PATH=$qtBin;%PATH%
ctest --test-dir "$buildPath" --output-on-failure --timeout 60
"@
    cmd /c $tests
    if ($LASTEXITCODE -ne 0) { throw "Tests failed." }
}

$exeSourcePath = Join-Path $appOutputDir "nginx-tools.exe"
if (!(Test-Path $exeSourcePath)) {
    throw "Missing built executable: $exeSourcePath"
}

New-Item -ItemType Directory -Force -Path $stagePath | Out-Null
Copy-Item $exeSourcePath $stagePath -Force
Get-ChildItem $appOutputDir -Filter "nginx-tool_*.qm" | ForEach-Object {
    Copy-Item $_.FullName $stagePath -Force
}
@"
[Paths]
Plugins=platforms
"@ | Set-Content -Path (Join-Path $stagePath "qt.conf") -Encoding ASCII

$exePath = Join-Path $stagePath "nginx-tools.exe"
if (!(Test-Path $exePath)) {
    throw "Missing built executable: $exePath"
}

& $windeployqt --force --release $exePath
if ($LASTEXITCODE -ne 0) { throw "windeployqt failed." }

$crtFiles = @(
    "concrt140.dll",
    "msvcp140.dll",
    "msvcp140_1.dll",
    "msvcp140_2.dll",
    "msvcp140_atomic_wait.dll",
    "msvcp140_codecvt_ids.dll",
    "vccorlib140.dll",
    "vcruntime140.dll",
    "vcruntime140_1.dll",
    "vcruntime140_threads.dll"
)

foreach ($crtFile in $crtFiles) {
    $sourcePath = Join-Path $msvcRuntimeDir $crtFile
    if (Test-Path $sourcePath) {
        Copy-Item $sourcePath $stagePath -Force
    }
}

$requiredArtifacts = @(
    (Join-Path $stagePath "nginx-tools.exe"),
    (Join-Path $stagePath "Qt5Core.dll"),
    (Join-Path $stagePath "Qt5Widgets.dll"),
    (Join-Path $stagePath "qt.conf"),
    (Join-Path $stagePath "platforms\qwindows.dll"),
    (Join-Path $stagePath "vcruntime140.dll"),
    (Join-Path $stagePath "msvcp140.dll")
)

foreach ($artifact in $requiredArtifacts) {
    if (!(Test-Path $artifact)) {
        throw "Missing packaged dependency: $artifact"
    }
}

if (Test-Path $zipPath) {
    Remove-Item -Force $zipPath
}
Compress-Archive -Path (Join-Path $stagePath "*") -DestinationPath $zipPath

Write-Host "Packaged Windows runtime at: $stagePath"
Write-Host "Zip archive: $zipPath"
