# Packaging Guide

This project can produce native runnable bundles for each target platform. There is no single binary that runs everywhere; instead, build and package on each target OS and CPU architecture so the correct Qt runtime and native libraries are bundled.

## Supported Targets

- Windows x64
- Linux x64
- Kylin Linux x64
- Linux ARM64

## Packaging Strategy

- Windows: build locally, install into a staging directory, then run `windeployqt` so the Qt runtime, plugins, and compiler runtime are copied next to `nginx-tools.exe`.
- Linux / Kylin / ARM64: build natively on the target platform, install into an AppDir-style folder, copy the required Qt plugins, gather non-system shared libraries, and launch via a wrapper script that sets `LD_LIBRARY_PATH` and `QT_PLUGIN_PATH`.
- Linux-family bundles include the `platforms` plugins (such as `qxcb` and `qoffscreen`) plus their dependent shared libraries so target machines do not need a preinstalled Qt runtime.

This avoids "missing dependency" failures caused by Qt platform plugins or missing Qt shared libraries.

## GitHub Release

If you want to publish release bundles to GitHub Releases, see:

- `docs/GITHUB_RELEASE.md`

That document covers both:

- publishing already-built local packages
- pushing a version tag and letting GitHub Actions build and publish the release automatically

## Windows

Requirements:

- Visual Studio 2022 Build Tools
- Qt 5.12.0 `msvc2017_64`
- PowerShell

Command:

```powershell
./scripts/package-windows.ps1
```

Outputs:

- Staging folder: `dist/windows/nginx-tools`
- Zip package: `dist/windows/nginx-tools-windows-x64.zip`

## Linux x64

Requirements:

- Native Linux build host
- `cmake`, C++17 compiler, Qt 5.12+
- `qmake` available on `PATH`

Command:

```bash
chmod +x scripts/package-linux.sh
./scripts/package-linux.sh
```

Outputs:

- Staging folder: `dist/linux/nginx-tools-linux`
- Tarball: `dist/linux/nginx-tools-linux.tar.gz`

Run:

```bash
cd dist/linux/nginx-tools-linux
./run-nginx-tools.sh
```

Notes:

- Prefer `run-nginx-tools.sh` over invoking `./nginx-tools` directly, because the wrapper sets the bundled Qt plugin and library paths first.
- The package is designed to avoid "Could not load the Qt platform plugin xcb" style startup failures on machines without Qt installed.

## Kylin

Package on a native Kylin machine:

```bash
chmod +x scripts/package-kylin.sh
./scripts/package-kylin.sh
```

Outputs:

- Staging folder: `dist/kylin/nginx-tools-kylin`
- Tarball: `dist/kylin/nginx-tools-kylin.tar.gz`

## Linux ARM64

Package on a native ARM64 Linux machine or in a matching ARM64 build environment:

```bash
chmod +x scripts/package-arm64-linux.sh
./scripts/package-arm64-linux.sh
```

Outputs:

- Staging folder: `dist/linux-arm64/nginx-tools-linux-arm64`
- Tarball: `dist/linux-arm64/nginx-tools-linux-arm64.tar.gz`

## Notes

- Do not try to reuse a Windows package on Linux, or an x64 Linux package on ARM64.
- For Linux-family targets, build on the same distribution family when possible to reduce ABI mismatch risk.
- The remote SSH workflow still depends on the target system having `ssh` and `scp` available for remote operations.
- Glibc and some base system libraries are intentionally not bundled; ship the package for the matching target OS family instead of trying to make one Linux archive run everywhere.
