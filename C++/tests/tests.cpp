#if defined(LR3_GTEST)
#include <gtest/gtest.h>
#define CASE(x) TEST(Data, x)
#define CHECK(x) ASSERT_TRUE(x)
#elif defined(LR3_BOOST)
#define BOOST_TEST_MODULE Data
#include <boost/test/unit_test.hpp>
#define CASE(x) BOOST_AUTO_TEST_CASE(x)
#define CHECK(x) BOOST_REQUIRE(x)
#elif defined(LR3_CATCH2)
#include <catch2/catch_test_macros.hpp>
#define CASE(x) TEST_CASE(#x)
#else
#error "Choose a test framework using CMake"
#endif
#include <adt/codec.hpp>
template <class F> bool fails(F f) {
  try {
    f();
  } catch (const std::exception &) {
    return true;
  }
  return false;
}
CASE(array) {
  Array<int> a;
  CHECK(a.values().empty());
  for (int i = 0; i < 20; i++)
    a.push(i);
  a.insert(0, 42);
  CHECK(a.erase(0) == 42);
  a.at(1) = 77;
  CHECK(a.values()[1] == 77);
  CHECK(fails([&] { a.erase(20); }));
  CHECK(fails([&] { a.insert(22, 0); }));
}
template <bool D> void links() {
  List<int, D> a;
  a.push(2);
  a.relative(2, false, 1);
  a.relative(2, true, 4);
  a.insert(2, 3);
  CHECK(a.at(3) == 4);
  CHECK(a.at(0) == 1);
  CHECK(a.values().size() == 4);
  CHECK(a.remove(2, 1) == 3);
  CHECK(a.remove(2, -1) == 1);
  CHECK(a.remove(4) == 4);
  CHECK(a.erase(0) == 2);
  CHECK(fails([&] { a.find(9); }));
  CHECK(fails([&] { a.erase(0); }));
  CHECK(fails([&] { a.insert(2, 0); }));
  a.push(0);
}
CASE(single) { links<false>(); }
CASE(double_list) { links<true>(); }
CASE(buffers) {
  Stack<int> s;
  Queue<int> q;
  for (int i = 0; i < 4; i++) {
    s.push(i);
    q.push(i);
  }
  CHECK(s.front() == 3);
  CHECK(q.front() == 0);
  CHECK(s.size() == 4);
  CHECK(q.size() == 4);
  CHECK(s.pop() == 3);
  CHECK(q.pop() == 0);
}
CASE(tree) {
  CompleteTree<int> t;
  CHECK(t.complete());
  for (int i = 0; i < 33; i++) {
    t.insert(i);
    CHECK(t.complete());
  }
  CHECK(t.contains(17));
  CHECK(!t.contains(-1));
  CHECK(t.values()[32] == 32);
}
template <class H> void table() {
  H h;
  for (int i = 0; i < 1000; i++)
    h.put(std::to_string(i), i);
  for (int i = 0; i < 1000; i++)
    CHECK(h.get(std::to_string(i)).value() == i);
  h.put("abc", 1);
  h.put("abc", 2);
  CHECK(h.get("abc").value() == 2);
  CHECK(h.del("abc"));
  CHECK(!h.del("abc"));
  CHECK(!h.get("abc").has_value());
}
CASE(chains) {
  table<Chain>();
  CHECK(fold("523456795") == 1774);
}
CASE(cuckoo) { table<Cuckoo>(); }
CASE(roundtrip) {
  Snapshot db;
  for (auto x : {"a b", "c\"d", "line\n2", ""}) {
    db.a.push(x);
    db.f.push(x);
    db.l.push(x);
    db.s.push(x);
    db.q.push(x);
    db.t.insert(x);
    db.put(x, -1);
  }
  for (bool bin : {false, true}) {
    auto path = bin ? "sample.bin" : "sample.txt";
    save(path, db.dump(), bin);
    auto copy = Snapshot::restore(load(path, bin));
    CHECK(copy->dump() == db.dump());
    CHECK(copy->c.get("a b").value() == -1);
  }
}
CASE(errors) {
  CHECK(fails([] { Snapshot::restore({"bad", "x"}); }));
  CHECK(fails([] { load("nonexistent.xyz", false); }));
  std::ofstream("short.dat") << "bad";
  CHECK(fails([] { load("short.dat", true); }));
  CHECK(fails([] { load("short.dat", false); }));
}
