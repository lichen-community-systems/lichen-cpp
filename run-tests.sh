#!/usr/bin/env bash

set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${ROOT}/build"

"${ROOT}/compile.sh"
ctest --test-dir "${BUILD_DIR}" --output-on-failure --no-tests=error "$@"
