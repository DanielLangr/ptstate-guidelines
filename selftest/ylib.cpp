#include "ylib.h"

#include <atomic>
#include <cmath>

namespace {
std::atomic<long> live{0};
std::atomic<double*> table{nullptr};
__thread double* tls = nullptr;
}  // namespace

void ylib_global_init(void) {
  double* t = new double[16];
  for (int i = 0; i < 16; ++i) t[i] = 2.0;
  live.fetch_add(1);
  table.store(t);
}
void ylib_global_free(void) {
  if (double* t = table.exchange(nullptr)) {
    delete[] t;
    live.fetch_sub(1);
  }
}
void ylib_thread_init(void) {
  tls = new double[16];  // no check: an earlier state of this thread is lost
  live.fetch_add(1);
}
void ylib_thread_free(void) {
  if (tls != nullptr) {
    delete[] tls;
    tls = nullptr;
    live.fetch_sub(1);
  }
}
double ylib_compute(double x) {
  const double* tab = table.load();
  if (tab == nullptr || tls == nullptr) return std::nan("");
  for (int i = 0; i < 16; ++i) tls[i] = tab[i] * x;
  return tls[0] + 1.0;
}
long ylib_live(void) { return live.load(); }
