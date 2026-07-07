param(
    [string]$BuildDir = "build-release-win",
    [string]$PackageDir = "dist\windows",
    [string]$QtRoot = "C:\Qt\Qt5.12.0\5.12.0\msvc2017_64",
    [string]$Generator = "NMake Makefiles",
    [switch]$SkipTests
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
$buildPath = Join-Path $repoRoot $BuildDir
$packagePath = Join-Path $repoRoot $PackageDir
$stagePath = Join-Path $packagePath "nginx-tools"
$zipPath = Join-Path $packagePath "nginx-tools-windows-x64.zip"
$qtBin = Join-Path $QtRoot "bin"
$qtCmake = Join-Path $QtRoot "lib\cmake\Qt5"
$windeployqt = Join-Path $qtBin "windeployqt.exe"
$vcvars = "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
$appOutputDir = Join-Path $buildPath "src\app"
$msvcRedistRoot = "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Redist\MSVC"

if (!(Test-Path $vcvars)) {
    throw "Missing vcvars64.bat: $vcvars"
}

if (!(Test-Path $windeployqt)) {
    throw "Missing windeployqt.exe: $windeployqt"
}

$msvcRuntimeDir = Get-ChildItem $msvcRedistRoot -Directory -ErrorAction Stop |
    Sort-Object Name -Descending |
    ForEach-Object { Join-Path $_.FullName "x64\Microsoft.VC143.CRT" } |
    Where-Object { Test-Path $_ } |
    Select-Object -First 1

if (-not $msvcRuntimeDir) {
    throw "Missing MSVC runtime directory under $msvcRedistRoot"
}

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
