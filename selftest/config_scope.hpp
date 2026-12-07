// scenarios.cpp for a library with per-thread functions only (ylib), used as guideline P1 prescribes.
// thread_begin/thread_end are the per-thread functions; the scenarios call them at the boundaries of
// API-level threads in the same way as thread_scope.hpp does.
#include "ylib.h"

namespace ptstate_test {
inline bool use(long i) { return ylib_compute(static_cast<double>(i)) == 2.0 * i + 1.0; }
inline void thread_begin() { ylib_thread_init(); }
inline void thread_end() { ylib_thread_free(); }
inline void main_begin() { ylib_global_init(); }
inline void main_end() { ylib_global_free(); }
inline long live_states() { return ylib_live(); }
constexpr bool reusable_after_end = true;
constexpr bool usable_after_main = false;  // the main thread has finalized its state by then
}  // namespace ptstate_test
