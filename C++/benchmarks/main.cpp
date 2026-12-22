#include "../include/adt/codec.hpp"
#include <chrono>
#include <iostream>
using Clock = std::chrono::steady_clock;
int main() {
  for (int n : {1000, 10000, 50000}) {
    auto t = Clock::now();
    auto lap = [&] {
      auto now = Clock::now();
      auto us = std::chrono::duration_cast<std::chrono::microseconds>(now - t)
                    .count();
      t = now;
      return us;
    };
    Array<int> a;
    for (int i = 0; i < n; ++i)
      a.push(i);
    auto arr = lap();
    Stack<int> s;
    for (int i = 0; i < n; ++i)
      s.push(i);
    auto stack = lap();
    long long sum = 0;
    while (s.size())
      sum += s.pop();
    auto pop = lap();
    std::cout << n << " " << arr << " " << stack << " " << pop << " us "
              << sum + a.at(n - 1) << '\n';
  }
}
