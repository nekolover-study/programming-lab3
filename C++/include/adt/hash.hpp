#pragma once
#include <algorithm>
#include <functional>
#include <optional>
#include <string>
#include <vector>
inline size_t fold(const std::string &k) {
  size_t h = 0;
  if (k.find_first_not_of("0123456789") == std::string::npos) {
    for (size_t i = 0; i < k.size(); i += 3)
      h += std::stoul(k.substr(i, 3));
  } else
    for (unsigned char c : k)
      h = 131 * h + c;
  return h;
}
using Entry = std::pair<std::string, long long>;
class Chain {
  std::vector<std::vector<Entry>> bins{16};
  size_t n = 0;

public:
  std::optional<long long> get(const std::string &k) const {
    for (auto &e : bins[fold(k) % bins.size()])
      if (e.first == k)
        return e.second;
    return {};
  }
  void put(std::string k, long long v) {
    auto &b = bins[fold(k) % bins.size()];
    for (auto &e : b)
      if (e.first == k) {
        e.second = v;
        return;
      }
    b.emplace_back(std::move(k), v);
    if (++n > bins.size()) {
      auto old = std::move(bins);
      bins.clear();
      bins.resize(old.size() * 2);
      n = 0;
      for (auto &row : old)
        for (auto &[key, value] : row)
          put(std::move(key), value);
    }
  }
  bool del(const std::string &k) {
    auto &b = bins[fold(k) % bins.size()];
    for (auto i = b.begin(); i != b.end(); ++i)
      if (i->first == k) {
        b.erase(i);
        --n;
        return true;
      }
    return false;
  }
  std::vector<std::string> keys() const {
    std::vector<std::string> a;
    for (auto &b : bins)
      for (auto &e : b)
        a.push_back(e.first);
    std::sort(a.begin(), a.end());
    return a;
  }
};
class Cuckoo {
  std::vector<std::optional<Entry>> cells{32};
  size_t n = 0, seed = 1;
  size_t pos(const std::string &k, size_t side) const {
    auto m = cells.size() / 2;
    return side * m +
           std::hash<std::string>{}(std::to_string(seed * 2 + side) + ":" + k) %
               m;
  }
  size_t locate(const std::string &k) const {
    for (size_t side = 0; side < 2; ++side) {
      auto i = pos(k, side);
      if (cells[i] && cells[i]->first == k)
        return i;
    }
    return cells.size();
  }

public:
  std::optional<long long> get(const std::string &k) const {
    auto i = locate(k);
    if (i == cells.size())
      return {};
    return cells[i]->second;
  }
  bool del(const std::string &k) {
    auto i = locate(k);
    if (i == cells.size())
      return false;
    cells[i].reset();
    --n;
    return true;
  }
  void put(std::string k, long long v) {
    auto i = locate(k);
    if (i != cells.size()) {
      cells[i]->second = v;
      return;
    }
    Entry item{std::move(k), v};
    if (n * 5 < cells.size() * 2)
      for (int j = 0; j < 64; ++j) {
        auto &slot = cells[pos(item.first, j % 2)];
        if (!slot) {
          slot = std::move(item);
          ++n;
          return;
        }
        std::swap(*slot, item);
      }
    auto old = std::move(cells);
    cells.clear();
    cells.resize(old.size() * 2);
    n = 0;
    ++seed;
    for (auto &e : old)
      if (e)
        put(std::move(e->first), e->second);
    put(std::move(item.first), item.second);
  }
};
