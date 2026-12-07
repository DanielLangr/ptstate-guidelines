// scenarios.cpp for the adapter of skill ptstate-adapter over xlib.
#include "adapter.hpp"
#include "xlib.h"

namespace ptstate_test {
inline bool use(long i) { return xlib_adapter::compute(static_cast<double>(i)) == 2.0 * i + 1.0; }
inline void thread_begin() {}
inline void thread_end() {}
inline void main_begin() {}
inline void main_end() { xlib_adapter::finalize(); }
inline long live_states() { return xlib_live(); }
constexpr bool reusable_after_end = true;
constexpr bool usable_after_main = true;
}  // namespace ptstate_test
