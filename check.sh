#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
base=$PWD
out="$base/results"
mkdir -p "$out"
build=$(mktemp -d)
trap 'rm -rf -- "$build"' EXIT
export LR3_REPORTS_ROOT="$out"
export LR3_COVERAGE_BUILD_DIR="$build/coverage"
cppcheck --std=c++20 --error-exitcode=1 -I C++/include C++/main.cpp C++/benchmarks/main.cpp C++/tests/tests.cpp \
  2>&1 | tee "$out/cppcheck.txt"
bash C++/build_reports.sh 2>&1 | tee "$out/cmake-tests.txt"
cp "$build/coverage/runs/google_test/"sample.{bin,txt} "$out/"

cmake -S C++ -B "$build/release" -G Ninja -DCMAKE_CXX_COMPILER=g++ \
  -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DLR3_BUILD_BENCHMARKS=ON
cmake --build "$build/release" --target lr3 lr3_benchmarks
"$build/release/lr3" 8 4 1 6 2 5 | tee "$out/demo-cpp.txt"
"$build/release/lr3_benchmarks" --benchmark_repetitions=3 --benchmark_min_time=0.1s \
  --benchmark_out="$out/bench-cpp.json" --benchmark_out_format=json \
  2>&1 | tee "$out/bench-cpp.txt"

cd "$base/Rust"
export CARGO_TARGET_DIR="$build/rust"
cargo clippy --all-targets -- -D warnings 2>&1 | tee "$out/clippy.txt"
cargo build --release --quiet
(cd "$build" && "$CARGO_TARGET_DIR/release/lab3") | tee "$out/bench-rust.txt"
cp "$build/rust.bin" "$out/"
cp "$build/rust.txt" "$out/sample-rust.txt"

llvm="$(rustc --print sysroot)/lib/rustlib/$(rustc -vV | sed -n 's/^host: //p')/bin"
export LLVM_PROFILE_FILE="$build/%p.profraw"
RUSTFLAGS="-C instrument-coverage" cargo test --lib 2>&1 | tee "$out/tests-rust.txt"
mapfile -t tests < <(find "$CARGO_TARGET_DIR/debug/deps" -type f -executable -name 'lab3-*')
[[ ${#tests[@]} == 1 ]] || { echo "Expected one Rust test executable" >&2; exit 1; }
"$llvm/llvm-profdata" merge -sparse "$build"/*.profraw -o "$build/tests.profdata"
opts=("${tests[0]}" -instr-profile="$build/tests.profdata" -ignore-filename-regex='tests.rs|/rustc/|/.cargo/')
"$llvm/llvm-cov" report "${opts[@]}" | tee "$out/coverage.txt"
"$llvm/llvm-cov" show "${opts[@]}" -format=html > "$out/Rust.html"
awk '/^TOTAL/ { ok = ($10+0 >= 85) } END { exit !ok }' "$out/coverage.txt"
