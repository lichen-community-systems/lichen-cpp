#!/usr/bin/env bash

set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${ROOT}/build"

if [ -d "${BUILD_DIR}" ]; then rm -rf "${BUILD_DIR}"; fi
