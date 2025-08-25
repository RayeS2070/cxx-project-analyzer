#include <fmt/format.h>

namespace {

class Bar {
 public:
  Bar() = default;

 private:
  int val_{};
};

auto foo() {
  for (auto i = 0; i < 10; ++i) {
    fmt::println("{}", i);
  }
}

class Singleton {
  Singleton() = default;

 public:
  Singleton &getInstance() {
    static Singleton instance;
    return instance;
  }
};

}  // namespace

int main([[maybe_unused]] int argn, [[maybe_unused]] char* argv[]) {
  foo();
  return 0;
}
