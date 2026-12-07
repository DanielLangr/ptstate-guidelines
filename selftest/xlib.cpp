#include "xlib.h"

#include <atomic>
#include <cmath>

struct xlib_temp {
  double scratch[16];
};
namespace {
std::atomic<long> live{0};
std::atomic<double*> table{nullptr};
}  // namespace

void xlib_table_init(void) {
  double* t = new double[16];
  for (int i = 0; i < 16; ++i) t[i] = 2.0;
  live.fetch_add(1);
  table.store(t);  // as the original: no check, an earlier table is lost
}
void xlib_table_free(void) {
  if (double* t = table.exchange(nullptr)) {
    delete[] t;
    live.fetch_sub(1);
  }
}
xlib_temp* xlib_temp_alloc(void) {
  live.fetch_add(1);
  return new xlib_temp;
}
void xlib_temp_free(xlib_temp* t) {
  delete t;
  live.fetch_sub(1);
}
double xlib_compute(xlib_temp* t, double x) {
  const double* tab = table.load();
  if (tab == nullptr || t == nullptr) return std::nan("");
  for (int i = 0; i < 16; ++i) t->scratch[i] = tab[i] * x;
  return t->scratch[0] + 1.0;
}
long xlib_live(void) { return live.load(); }
