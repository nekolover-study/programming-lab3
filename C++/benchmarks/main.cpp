#include <adt/adt.hpp>
#include <benchmark/benchmark.h>
#include <cstdint>

static void ArrayPush(benchmark::State &state) {
  const int n = static_cast<int>(state.range(0));
  for (auto _ : state) {
    Array<std::int64_t> a;
    for (int i = 0; i < n; ++i)
      a.push(i);
    benchmark::DoNotOptimize(a.at(n - 1));
    benchmark::ClobberMemory();
  }
}

static void StackPush(benchmark::State &state) {
  const int n = static_cast<int>(state.range(0));
  for (auto _ : state) {
    Stack<std::int64_t> s;
    for (int i = 0; i < n; ++i)
      s.push(i);
    benchmark::DoNotOptimize(s.front());
    benchmark::ClobberMemory();
  }
}

static void StackPop(benchmark::State &state) {
  const int n = static_cast<int>(state.range(0));
  for (auto _ : state) {
    state.PauseTiming();
    Stack<std::int64_t> s;
    for (int i = 0; i < n; ++i)
      s.push(i);
    state.ResumeTiming();
    std::int64_t sum = 0;
    while (s.size())
      sum += s.pop();
    benchmark::DoNotOptimize(sum);
    if (sum != std::int64_t(n) * (n - 1) / 2)
      state.SkipWithError("invalid stack sum");
  }
}

static void Sizes(benchmark::internal::Benchmark *b) {
  b->Arg(1000)->Arg(10000)->Arg(50000)->Unit(benchmark::kMicrosecond);
}
BENCHMARK(ArrayPush)->Apply(Sizes);
BENCHMARK(StackPush)->Apply(Sizes);
BENCHMARK(StackPop)->Apply(Sizes);
