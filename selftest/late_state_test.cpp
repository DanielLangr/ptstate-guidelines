// Self-test of a limit of the library-owned state (skills/ptstate-library, "Cost"): a state that a thread
// creates after its Owner object was destroyed, in a call from the destructor of a thread_local object that
// is destroyed later, is released only by finalize(). Checks that such a call still works, that each such
// thread leaves exactly one state, that threads without such a call leave none, and that finalize()
// releases the states left. Exit status 0 = passed.
#include <cstdio>
#include <thread>

#include "mylib.hpp"

static bool ok = true;
static void expect(bool cond, const char* what) {
  if (!cond) {
    std::printf("FAIL: %s (live states: %ld)\n", what, mylib::live_states());
    ok = false;
  }
}

// Constructed before the first use of the library in the thread, so it is destroyed after the Owner object
// of the library: its destructor uses the library once more.
struct Late {
  ~Late() {
    if (mylib::compute(1.0) != 3.0) ok = false;
  }
};

int main() {
  const int n = 5;
  for (int i = 0; i < n; ++i) {
    std::thread t([] {
      thread_local Late late;
      (void)late;
      if (mylib::compute(2.0) != 5.0) ok = false;
    });
    t.join();
  }
  expect(mylib::live_states() == n, "one state left by each thread with a late use");

  for (int i = 0; i < n; ++i) {
    std::thread t([] {
      if (mylib::compute(2.0) != 5.0) ok = false;
    });
    t.join();
  }
  expect(mylib::live_states() == n, "no state left by threads without a late use");

  mylib::finalize();
  expect(mylib::live_states() == 0, "finalize() releases the states left");

  if (!ok) std::printf("FAIL: late_state_test\n");
  return ok ? 0 : 1;
}
