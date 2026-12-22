#pragma once
#include <algorithm>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

template <class T> class Array {
  std::unique_ptr<T[]> buf;
  size_t n = 0, cap = 0;

public:
  size_t size() const { return n; }
  T &at(size_t i) {
    if (i >= n)
      throw std::out_of_range("index");
    return buf[i];
  }
  void insert(size_t i, T v) {
    if (i > n)
      throw std::out_of_range("index");
    if (n == cap) {
      size_t c = cap ? cap * 2 : 4;
      auto next = std::make_unique<T[]>(c);
      for (size_t j = 0; j < n; ++j)
        next[j] = std::move(buf[j]);
      buf = std::move(next);
      cap = c;
    }
    for (size_t j = n; j > i; --j)
      buf[j] = std::move(buf[j - 1]);
    buf[i] = std::move(v);
    ++n;
  }
  void push(T x) { insert(n, std::move(x)); }
  T erase(size_t i) {
    T old = std::move(at(i));
    for (size_t j = i + 1; j < n; ++j)
      buf[j - 1] = std::move(buf[j]);
    buf[--n] = T{};
    return old;
  }
  std::vector<T> values() const {
    if (!n)
      return {};
    return {buf.get(), buf.get() + n};
  }
};

struct NoPrev {};
template <class T, bool Double> class List {
  struct Node {
    T value;
    Node *next = nullptr;
    std::conditional_t<Double, Node *, NoPrev> prev{};
  };
  Node *head = nullptr, *tail = nullptr;
  size_t n = 0;
  Node *node(size_t i) const {
    if (i >= n)
      throw std::out_of_range("index");
    if constexpr (Double) {
      if (i >= n / 2) {
        Node *p = tail;
        for (size_t j = n - 1; j > i; --j)
          p = p->prev;
        return p;
      }
    }
    auto p = head;
    while (i--)
      p = p->next;
    return p;
  }

public:
  List() = default;
  List(const List &) = delete;
  List &operator=(const List &) = delete;
  ~List() {
    while (head) {
      auto p = head;
      head = p->next;
      delete p;
    }
  }
  size_t size() const { return n; }
  T &at(size_t i) { return node(i)->value; }
  void insert(size_t i, T x) {
    if (i > n)
      throw std::out_of_range("index");
    Node *before = i == n ? tail : (i ? node(i - 1) : nullptr);
    Node *after = before ? before->next : head;
    auto p = new Node{std::move(x), after};
    if constexpr (Double) {
      p->prev = before;
      if (after)
        after->prev = p;
    }
    if (before)
      before->next = p;
    else
      head = p;
    if (!after)
      tail = p;
    ++n;
  }
  void push(T x) { insert(n, std::move(x)); }
  T erase(size_t i) {
    Node *p = node(i);
    Node *before;
    if constexpr (Double)
      before = p->prev;
    else
      before = i ? node(i - 1) : nullptr;
    if (before)
      before->next = p->next;
    else
      head = p->next;
    if constexpr (Double) {
      if (p->next)
        p->next->prev = before;
    }
    if (tail == p)
      tail = before;
    T v = std::move(p->value);
    delete p;
    --n;
    return v;
  }
  size_t find(const T &x) const {
    size_t i = 0;
    for (auto p = head; p; p = p->next, ++i)
      if (p->value == x)
        return i;
    throw std::invalid_argument("missing value");
  }
  void relative(const T &key, bool after, T value) {
    insert(find(key) + after, std::move(value));
  }
  T remove(const T &key, int offset = 0) { return erase(find(key) + offset); }
  std::vector<T> values() const {
    std::vector<T> a;
    for (auto p = head; p; p = p->next)
      a.push_back(p->value);
    return a;
  }
};
template <class T, bool Lifo> class Buffer {
  List<T, false> data;

public:
  void push(T x) { data.insert(Lifo ? 0 : data.size(), std::move(x)); }
  T pop() { return data.erase(0); }
  T &front() { return data.at(0); }
  size_t size() const { return data.size(); }
  std::vector<T> values() const { return data.values(); }
};
template <class T> using Stack = Buffer<T, true>;
template <class T> using Queue = Buffer<T, false>;

template <class T> class CompleteTree {
  struct Node {
    T value;
    Node *left = nullptr, *right = nullptr;
  };
  Array<std::unique_ptr<Node>> nodes;

public:
  void insert(T x) {
    size_t i = nodes.size();
    nodes.push(std::make_unique<Node>(Node{std::move(x)}));
    if (i) {
      auto &p = nodes.at((i - 1) / 2);
      (i % 2 ? p->left : p->right) = nodes.at(i).get();
    }
  }
  bool contains(const T &x) {
    for (size_t i = 0; i < nodes.size(); ++i)
      if (nodes.at(i)->value == x)
        return true;
    return false;
  }
  bool complete() {
    Queue<Node *> q;
    if (nodes.size())
      q.push(nodes.at(0).get());
    bool gap = false;
    size_t count = 0;
    while (q.size()) {
      auto p = q.pop();
      if (!p) {
        gap = true;
        continue;
      }
      if (gap)
        return false;
      ++count;
      q.push(p->left);
      q.push(p->right);
    }
    return count == nodes.size();
  }
  std::vector<T> values() {
    std::vector<T> a;
    for (size_t i = 0; i < nodes.size(); ++i)
      a.push_back(nodes.at(i)->value);
    return a;
  }
};
