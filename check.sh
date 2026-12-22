#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
base=$PWD
out=$base/results
mkdir -p "$out"
tmp=$(mktemp -d)
cp -r C++/include C++/benchmarks C++/tests "$tmp/"
cd "$tmp"
cppcheck --std=c++20 --error-exitcode=1 benchmarks/main.cpp 2>&1 | tee "$out/cppcheck.txt"
for suite in Google Boost Doctest; do
 case "$suite" in
 Google) opts=(-DGOOGLE -lgtest_main -lgtest);;
 Boost) opts=(-DBOOST -lboost_unit_test_framework);;
 Doctest) opts=();;
 esac
 g++ -std=c++20 -O0 --coverage tests/tests.cpp "${opts[@]}" -pthread -o "$suite"
 ./"$suite" 2>&1 | tee "$out/$suite.txt"
 gcov -j "$suite-tests.gcno" > /dev/null
 python3 "$base/C++/coverage.py" "$suite-tests.gcov.json.gz" "$suite.html"
 cp "$suite.html" "$out/"
done
g++ -std=c++20 -O2 benchmarks/main.cpp -o bench
./bench | tee "$out/bench-cpp.txt"
cp sample.bin sample.txt "$out/"
cd "$base/Rust"
cargo clippy --all-targets -- -D warnings 2>&1 | tee "$out/clippy.txt"
cargo run --release --quiet | tee "$out/bench-rust.txt"
mv rust.bin "$out/"; mv rust.txt "$out/sample-rust.txt"
llvm="$(rustc --print sysroot)/lib/rustlib/$(rustc -vV | sed -n 's/^host: //p')/bin"
export LLVM_PROFILE_FILE="$tmp/%p.profraw"
RUSTFLAGS="-C instrument-coverage" cargo test --lib --message-format=json > "$tmp/build.log"
cat "$tmp/build.log" | grep -v '^{' | tee "$out/tests-rust.txt"
exe=$(python3 -c 'import json,sys;print(next(r["executable"] for r in map(json.loads,filter(lambda s:s.startswith("{"),sys.stdin)) if r.get("executable")))' < "$tmp/build.log")
"$llvm/llvm-profdata" merge -sparse "$tmp"/*.profraw -o "$tmp/data"
opts=("$exe" -instr-profile="$tmp/data" -ignore-filename-regex='tests.rs|/rustc/|/.cargo/')
"$llvm/llvm-cov" report "${opts[@]}" | tee "$out/coverage.txt"
"$llvm/llvm-cov" show "${opts[@]}" -format=html > "$out/Rust.html"
awk '/^TOTAL/{if ($10+0<85)exit 1}' "$out/coverage.txt"
