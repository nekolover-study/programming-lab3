#pragma once
#include "adt.hpp"
#include "hash.hpp"
#include <cstdint>
#include <fstream>
#include <iomanip>
using Record = std::vector<std::string>;
// Строки с длиной в байтах. Первое поле определяет тип структуры.
inline void save(const std::string &path, const Record &fields, bool binary) {
  std::ofstream out(path, std::ios::binary);
  out.exceptions(std::ios::failbit | std::ios::badbit);
  for (auto &x : fields) {
    if (binary) {
      uint64_t len = x.size();
      out.write(reinterpret_cast<const char *>(&len), sizeof len);
      out.write(x.data(), len);
    } else
      out << std::quoted(x) << '\n';
  }
  out.close();
}
inline Record load(const std::string &path, bool binary) {
  std::ifstream in(path, std::ios::binary);
  if (!in)
    throw std::runtime_error("open");
  Record result;
  while (in.peek() != EOF) {
    std::string field;
    if (binary) {
      uint64_t n = 0;
      if (!in.read(reinterpret_cast<char *>(&n), sizeof n) || n > 16777216)
        throw std::runtime_error("size");
      field.resize(n);
      if (!in.read(field.data(), n))
        throw std::runtime_error("truncated");
    } else if (!(in >> std::quoted(field)) || in.get() != '\n')
      throw std::runtime_error("text");
    result.push_back(field);
  }
  return result;
}
class Snapshot {
public:
  Array<std::string> a;
  List<std::string, false> f;
  List<std::string, true> l;
  Stack<std::string> s;
  Queue<std::string> q;
  CompleteTree<std::string> t;
  Chain h;
  Cuckoo c;
  Record dump() {
    Record r;
    auto append = [&](std::string tag, Record data) {
      for (auto &x : data) {
        r.push_back(tag);
        r.push_back(x);
      }
    };
    append("M", a.values());
    append("F", f.values());
    append("L", l.values());
    auto v = s.values();
    std::reverse(v.begin(), v.end());
    append("S", v);
    append("Q", q.values());
    append("T", t.values());
    for (auto &k : h.keys()) {
      r.push_back("H");
      r.push_back(k);
      r.push_back(std::to_string(h.get(k).value()));
    }
    return r;
  }
  void put(const std::string &k, long long v) {
    h.put(k, v);
    c.put(k, v);
  }
  static std::unique_ptr<Snapshot> restore(const Record &r) {
    auto db = std::make_unique<Snapshot>();
    size_t i = 0;
    while (i < r.size()) {
      auto tag = r.at(i++);
      auto x = r.at(i++);
      if (tag == "M")
        db->a.push(x);
      else if (tag == "F")
        db->f.push(x);
      else if (tag == "L")
        db->l.push(x);
      else if (tag == "S")
        db->s.push(x);
      else if (tag == "Q")
        db->q.push(x);
      else if (tag == "T")
        db->t.insert(x);
      else if (tag == "H")
        db->put(x, std::stoll(r.at(i++)));
      else
        throw std::invalid_argument("tag");
    }
    return db;
  }
};
