#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
build=${LR3_COVERAGE_BUILD_DIR:-build-coverage}
reports=${LR3_REPORTS_ROOT:-"$PWD"}
cmake -S . -B "$build" -G Ninja -DCMAKE_CXX_COMPILER=g++ \
  -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DLR3_ENABLE_COVERAGE=ON \
  -DPython3_EXECUTABLE="$(command -v "${PYTHON:-python3}")" \
  -DLR3_REPORTS_ROOT="$reports"
cmake --build "$build" --parallel 2 --target coverage
for name in gtest boost catch; do
  echo "$reports/build_$name/coverage_$name.html"
done
