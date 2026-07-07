#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="${BUILD_DIR:-build-release-linux}"
PACKAGE_DIR="${PACKAGE_DIR:-dist/linux}"
PACKAGE_NAME="${PACKAGE_NAME:-nginx-tools-linux}"
BUILD_TYPE="${BUILD_TYPE:-Release}"
CMAKE_PREFIX_PATH="${CMAKE_PREFIX_PATH:-}"
QT_QMAKE="${QT_QMAKE:-qmake}"
SKIP_TESTS="${SKIP_TESTS:-0}"

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_PATH="${REPO_ROOT}/${BUILD_DIR}"
PACKAGE_PATH="${REPO_ROOT}/${PACKAGE_DIR}"
APPDIR="${PACKAGE_PATH}/${PACKAGE_NAME}"
LIBDIR="${APPDIR}/lib"
PLUGINDIR="${APPDIR}/plugins"
APPBIN="${APPDIR}/nginx-tools"

mkdir -p "${PACKAGE_PATH}"
rm -rf "${APPDIR}"

cmake_args=(-S "${REPO_ROOT}" -B "${BUILD_PATH}" -DBUILD_TESTS=ON -DCMAKE_BUILD_TYPE="${BUILD_TYPE}")
if [[ -n "${CMAKE_PREFIX_PATH}" ]]; then
  cmake_args+=(-DCMAKE_PREFIX_PATH="${CMAKE_PREFIX_PATH}")
fi
cmake "${cmake_args[@]}"
cmake --build "${BUILD_PATH}" -j"$(getconf _NPROCESSORS_ONLN || echo 4)"

if [[ "${SKIP_TESTS}" != "1" ]]; then
  ctest --test-dir "${BUILD_PATH}" --output-on-failure --timeout 60
fi

cmake --install "${BUILD_PATH}" --prefix "${APPDIR}"

mkdir -p "${LIBDIR}" "${PLUGINDIR}"

QT_PREFIX="$("${QT_QMAKE}" -query QT_INSTALL_PREFIX)"
QT_PLUGIN_DIR="$("${QT_QMAKE}" -query QT_INSTALL_PLUGINS)"

cat > "${APPDIR}/qt.conf" <<'EOF'
[Paths]
Plugins=plugins
EOF

copy_plugin_dir() {
  local name="$1"
  if [[ -d "${QT_PLUGIN_DIR}/${name}" ]]; then
    mkdir -p "${PLUGINDIR}/${name}"
    cp -a "${QT_PLUGIN_DIR}/${name}/." "${PLUGINDIR}/${name}/"
  fi
}

copy_plugin_dir platforms
copy_plugin_dir imageformats
copy_plugin_dir iconengines
copy_plugin_dir styles
copy_plugin_dir sqldrivers
copy_plugin_dir platforminputcontexts
copy_plugin_dir xcbglintegrations

should_skip_lib() {
  local lib="$1"
  local name
  name="$(basename "$lib")"
  case "$name" in
    linux-vdso.so.*|ld-linux*.so.*|ld-musl-*.so.*)
      return 0
      ;;
    libc.so.*|libm.so.*|libpthread.so.*|librt.so.*|libdl.so.*|libutil.so.*|libanl.so.*|libresolv.so.*)
      return 0
      ;;
    *)
      return 1
      ;;
  esac
}

resolve_dep() {
  local dep="$1"
  readlink -f "$dep" 2>/dev/null || printf '%s\n' "$dep"
}

declare -A SEEN_DEPS=()

copy_deps_recursive() {
  local queue=("$1")
  local item dep resolved target_name

  while [[ "${#queue[@]}" -gt 0 ]]; do
    item="${queue[0]}"
    queue=("${queue[@]:1}")

    while read -r dep; do
      [[ -z "${dep}" ]] && continue
      [[ ! -e "${dep}" ]] && continue

      resolved="$(resolve_dep "${dep}")"
      [[ ! -f "${resolved}" ]] && continue

      if should_skip_lib "${resolved}"; then
        continue
      fi

      if [[ -n "${SEEN_DEPS["${resolved}"]+x}" ]]; then
        continue
      fi

      SEEN_DEPS["${resolved}"]=1
      target_name="$(basename "${resolved}")"
      cp -uL "${resolved}" "${LIBDIR}/${target_name}"
      queue+=("${resolved}")
    done < <(ldd "${item}" | awk '/=>/ && $3 ~ /^\// { print $3 }')
  done
}

copy_deps_recursive "${APPBIN}"
while IFS= read -r -d '' plugin; do
  copy_deps_recursive "${plugin}"
done < <(find "${PLUGINDIR}" -type f \( -name "*.so" -o -name "*.so.*" \) -print0)

cat > "${APPDIR}/run-nginx-tools.sh" <<'EOF'
#!/usr/bin/env bash
set -euo pipefail
APPDIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
export LD_LIBRARY_PATH="${APPDIR}/lib:${LD_LIBRARY_PATH:-}"
export QT_PLUGIN_PATH="${APPDIR}/plugins"
export QT_QPA_PLATFORM_PLUGIN_PATH="${APPDIR}/plugins/platforms"
exec "${APPDIR}/nginx-tools" "$@"
EOF
chmod +x "${APPDIR}/run-nginx-tools.sh"

tar -C "${PACKAGE_PATH}" -czf "${PACKAGE_PATH}/${PACKAGE_NAME}.tar.gz" "${PACKAGE_NAME}"
echo "Packaged Linux runtime at: ${APPDIR}"
echo "Tarball: ${PACKAGE_PATH}/${PACKAGE_NAME}.tar.gz"
