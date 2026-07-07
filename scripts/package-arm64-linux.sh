#!/usr/bin/env bash
set -euo pipefail

export PACKAGE_DIR="${PACKAGE_DIR:-dist/linux-arm64}"
export PACKAGE_NAME="${PACKAGE_NAME:-nginx-tools-linux-arm64}"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec "${SCRIPT_DIR}/package-linux.sh"
