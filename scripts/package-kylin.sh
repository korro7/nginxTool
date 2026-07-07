#!/usr/bin/env bash
set -euo pipefail

export PACKAGE_DIR="${PACKAGE_DIR:-dist/kylin}"
export PACKAGE_NAME="${PACKAGE_NAME:-nginx-tools-kylin}"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec "${SCRIPT_DIR}/package-linux.sh"
