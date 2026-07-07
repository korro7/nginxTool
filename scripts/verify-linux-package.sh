#!/usr/bin/env bash
set -euo pipefail

APPDIR="${1:-dist/release/linux/nginx-tools-linux-x64-release}"
if [[ ! -d "${APPDIR}" ]]; then
  printf 'Package directory does not exist: %s\n' "${APPDIR}" >&2
  exit 1
fi

APPDIR="$(cd "${APPDIR}" && pwd)"
APPBIN="${APPDIR}/nginx-tools"

test -x "${APPBIN}"
test -f "${APPDIR}/qt.conf"
test -f "${APPDIR}/plugins/platforms/libqoffscreen.so"
test -f "${APPDIR}/plugins/platforms/libqxcb.so"
test -f "${APPDIR}/nginx-tool_zh_CN.qm"

missing="$(LD_LIBRARY_PATH="${APPDIR}/lib" ldd "${APPBIN}" | grep 'not found' || true)"
if [[ -n "${missing}" ]]; then
  printf 'Missing shared libraries:\n%s\n' "${missing}" >&2
  exit 1
fi

set +e
QT_QPA_PLATFORM=offscreen timeout 5s "${APPDIR}/run-nginx-tools.sh" > /tmp/nginx-tools-release.log 2>&1
status=$?
set -e

if [[ ${status} -ne 124 ]]; then
  cat /tmp/nginx-tools-release.log >&2
  printf 'Packaged application exited unexpectedly with status %s.\n' "${status}" >&2
  exit 1
fi

printf 'Linux package verification passed: %s\n' "${APPDIR}"
