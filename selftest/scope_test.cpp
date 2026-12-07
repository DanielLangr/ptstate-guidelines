// Self-test of thread_scope.hpp: nested scopes, a use in the sequential part before a parallel region,
// threads of another API. Exit status 0 = passed.
#include <atomic>
#include <cstdio>
#include <thread>
#include <vector>

#include "thread_scope.hpp"

static std::atomic<bool> ok{true};
static void use(long i) {
  if (ylib_compute(static_cast<double>(i)) != 2.0 * i + 1.0) ok.store(false);
}

int main() {
  ylib_global_init();
  {
    ylib_scope main_scope;  // the sequential part
    use(1);
#pragma omp parallel num_threads(4)
    {
      ylib_scope s;  // a no-op in the primary thread
      for (int i = 0; i < 100; ++i) use(i);
    }
    use(2);
    std::vector<std::thread> ts;
    for (int t = 0; t < 3; ++t)
      ts.emplace_back([] {
        ylib_scope s;
        ylib_scope nested;
        for (int i = 0; i < 100; ++i) use(i);
      });
    for (auto& t : ts) t.join();
  }
  ylib_global_free();
  if (!ok.load() || ylib_live() != 0) {
    std::fprintf(stderr, "scope_test: FAILED (ok=%d, live=%ld)\n", (int)ok.load(), ylib_live());
    return 1;
  }
  return 0;
}
