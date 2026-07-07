# GitHub Release Flow

This project supports two release publishing paths:

1. Publish the packages you already built locally.
2. Push a version tag and let GitHub Actions build and publish the release automatically.

## Recommended Versioning

- Tag format: `v0.1.0`
- Release title: `NginxTools v0.1.0`

## Path A: Publish Existing Local Packages

Use this path when you already have verified packages on your machine, such as:

- `dist/release/windows/nginx-tools-windows-x64.zip`
- `dist/release/linux/nginx-tools-linux-x64-release.tar.gz`

### 1. Prepare a GitHub token

Create a token with at least:

- `repo`

Then export it before publishing.

PowerShell:

```powershell
$env:GITHUB_TOKEN = "YOUR_TOKEN"
```

### 2. Publish the release

```powershell
./scripts/publish-github-release.ps1 -Version 0.1.0
```

Optional flags:

```powershell
./scripts/publish-github-release.ps1 `
  -Version 0.1.0 `
  -Draft `
  -PreRelease `
  -NotesFile docs/release-notes/v0.1.0.md
```

What the script does:

- verifies the Windows and Linux package files exist
- creates and pushes the Git tag if needed
- creates or updates the GitHub Release
- uploads both assets
- auto-generates a checksum table when no notes file is provided

## Path B: Tag-Driven Automatic Release

This repository includes a GitHub Actions workflow at:

- `.github/workflows/release.yml`

Trigger it by pushing a version tag:

```bash
git tag v0.1.0
git push origin v0.1.0
```

What the workflow does:

- builds and tests on Windows
- builds and tests on Linux
- packages both release bundles
- uploads the package files to a GitHub Release for that tag

## Default Output Names

The automated workflow publishes these asset names:

- `nginx-tools-windows-x64.zip`
- `nginx-tools-linux-x64-release.tar.gz`

## Runner Notes

- Windows release packaging uses `windeployqt` and bundles `platforms/qwindows.dll`.
- Linux release packaging bundles Qt plugins and shared libraries, then launches through `run-nginx-tools.sh`.
- Linux packages should still be validated on the target distribution family before production rollout.
