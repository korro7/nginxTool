param(
    [Parameter(Mandatory = $true)]
    [string]$Version,
    [string]$Repository = "korro7/nginxTool",
    [string]$WindowsPackage = "dist\release\windows\nginx-tools-windows-x64.zip",
    [string]$LinuxPackage = "dist\release\linux\nginx-tools-linux-x64-release.tar.gz",
    [string]$NotesFile = "",
    [string]$ReleaseTitle = "",
    [switch]$Draft,
    [switch]$PreRelease
)

$ErrorActionPreference = "Stop"

function Resolve-ArtifactPath {
    param(
        [string]$RepoRoot,
        [string]$PathValue
    )

    if ([System.IO.Path]::IsPathRooted($PathValue)) {
        return $PathValue
    }

    return (Join-Path $RepoRoot $PathValue)
}

function Get-AuthHeaders {
    $token = if ($env:GITHUB_TOKEN) { $env:GITHUB_TOKEN } elseif ($env:GH_TOKEN) { $env:GH_TOKEN } else { "" }
    if (-not $token) {
        throw "Missing GITHUB_TOKEN or GH_TOKEN. Export one before publishing the GitHub Release."
    }

    return @{
        "Authorization" = "Bearer $token"
        "Accept" = "application/vnd.github+json"
        "X-GitHub-Api-Version" = "2022-11-28"
    }
}

function Invoke-GitHubJson {
    param(
        [string]$Method,
        [string]$Uri,
        [hashtable]$Headers,
        $Body = $null,
        [switch]$AllowNotFound
    )

    try {
        if ($null -ne $Body) {
            $json = $Body | ConvertTo-Json -Depth 10
            return Invoke-RestMethod -Method $Method -Uri $Uri -Headers $Headers -Body $json -ContentType "application/json; charset=utf-8"
        }

        return Invoke-RestMethod -Method $Method -Uri $Uri -Headers $Headers
    } catch {
        if ($AllowNotFound -and $_.Exception.Response.StatusCode.Value__ -eq 404) {
            return $null
        }
        throw
    }
}

function Ensure-LocalTag {
    param(
        [string]$TagName,
        [string]$RepoRoot
    )

    Push-Location $RepoRoot
    try {
        git rev-parse --verify $TagName *> $null
        if ($LASTEXITCODE -ne 0) {
            git tag -a $TagName -m "Release $TagName"
            if ($LASTEXITCODE -ne 0) {
                throw "Failed to create local tag $TagName"
            }
        }

        git push origin $TagName
        if ($LASTEXITCODE -ne 0) {
            throw "Failed to push tag $TagName to origin"
        }
    } finally {
        Pop-Location
    }
}

function New-ReleaseBody {
    param(
        [string]$VersionValue,
        [System.IO.FileInfo[]]$Artifacts
    )

    $lines = @(
        "# NginxTools $VersionValue",
        "",
        "## Assets",
        "",
        "| File | Size | SHA256 |",
        "| --- | ---: | --- |"
    )

    foreach ($artifact in $Artifacts) {
        $hash = (Get-FileHash -Algorithm SHA256 -LiteralPath $artifact.FullName).Hash.ToLowerInvariant()
        $lines += "| $($artifact.Name) | $([Math]::Round($artifact.Length / 1MB, 2)) MB | `$hash` |"
    }

    $lines += ""
    $lines += "## Notes"
    $lines += ""
    $lines += "- Windows package bundles the Qt platform plugin and MSVC runtime."
    $lines += "- Linux package bundles Qt libraries, plugins, and launcher wrapper."
    $lines += "- Verify the package on the target OS family before production rollout."

    return ($lines -join [Environment]::NewLine)
}

$repoRoot = Split-Path -Parent $PSScriptRoot
$tagName = if ($Version.StartsWith("v")) { $Version } else { "v$Version" }
$releaseName = if ($ReleaseTitle) { $ReleaseTitle } else { "NginxTools $tagName" }
$windowsPath = Resolve-ArtifactPath -RepoRoot $repoRoot -PathValue $WindowsPackage
$linuxPath = Resolve-ArtifactPath -RepoRoot $repoRoot -PathValue $LinuxPackage

$artifacts = @(
    Get-Item -LiteralPath $windowsPath -ErrorAction Stop,
    Get-Item -LiteralPath $linuxPath -ErrorAction Stop
)

$headers = Get-AuthHeaders
Ensure-LocalTag -TagName $tagName -RepoRoot $repoRoot

if ($NotesFile) {
    $resolvedNotesFile = Resolve-ArtifactPath -RepoRoot $repoRoot -PathValue $NotesFile
    $releaseBody = Get-Content -LiteralPath $resolvedNotesFile -Raw
} else {
    $releaseBody = New-ReleaseBody -VersionValue $tagName -Artifacts $artifacts
}

$apiBase = "https://api.github.com/repos/$Repository"
$existingRelease = Invoke-GitHubJson -Method GET -Uri "$apiBase/releases/tags/$tagName" -Headers $headers -AllowNotFound

$releasePayload = @{
    tag_name = $tagName
    target_commitish = "main"
    name = $releaseName
    body = $releaseBody
    draft = [bool]$Draft
    prerelease = [bool]$PreRelease
    generate_release_notes = $false
}

if ($existingRelease) {
    $release = Invoke-GitHubJson -Method PATCH -Uri "$apiBase/releases/$($existingRelease.id)" -Headers $headers -Body $releasePayload
} else {
    $release = Invoke-GitHubJson -Method POST -Uri "$apiBase/releases" -Headers $headers -Body $releasePayload
}

foreach ($artifact in $artifacts) {
    $assetName = $artifact.Name
    $matchedAsset = $release.assets | Where-Object { $_.name -eq $assetName } | Select-Object -First 1
    if ($matchedAsset) {
        Invoke-RestMethod -Method DELETE -Uri "$apiBase/releases/assets/$($matchedAsset.id)" -Headers $headers | Out-Null
    }

    $uploadHeaders = @{
        "Authorization" = $headers.Authorization
        "Accept" = $headers.Accept
        "X-GitHub-Api-Version" = $headers."X-GitHub-Api-Version"
        "Content-Type" = "application/octet-stream"
    }

    $uploadUri = "https://uploads.github.com/repos/$Repository/releases/$($release.id)/assets?name=$([uri]::EscapeDataString($assetName))"
    Invoke-RestMethod -Method POST -Uri $uploadUri -Headers $uploadHeaders -InFile $artifact.FullName | Out-Null
}

Write-Host "Published GitHub Release: $($release.html_url)"
Write-Host "Tag: $tagName"
Write-Host "Assets:"
foreach ($artifact in $artifacts) {
    Write-Host " - $($artifact.FullName)"
}
