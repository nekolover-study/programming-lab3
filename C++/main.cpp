#include <adt/codec.hpp>
#include <iostream>

int main(int argc, char **argv) {
  Snapshot data;
  for (int i = 1; i < argc; ++i) {
    std::string value = argv[i];
    data.a.push(value);
    data.f.push(value);
    data.l.push(value);
    data.s.push(value);
    data.q.push(value);
    data.t.insert(value);
    data.put(value, i);
  }

  auto restored = Snapshot::restore(data.dump());
  if (restored->dump() != data.dump() || !restored->t.complete())
    return 1;

  std::cout << "Array size: " << restored->a.size() << '\n';
  std::cout << "Stack:";
  while (restored->s.size())
    std::cout << ' ' << restored->s.pop();
  std::cout << "\nQueue:";
  while (restored->q.size())
    std::cout << ' ' << restored->q.pop();
  std::cout << "\nComplete tree: OK\n";
}
