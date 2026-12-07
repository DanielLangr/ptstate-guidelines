/* Stand-in for a third-party C library with hidden per-thread state and per-thread functions only.
   For the self-test of thread_scope.hpp. */
#ifndef YLIB_H
#define YLIB_H
#ifdef __cplusplus
extern "C" {
#endif
void ylib_global_init(void);
void ylib_global_free(void);
void ylib_thread_init(void);   /* not idempotent: a second call in a thread leaks the first state */
void ylib_thread_free(void);
double ylib_compute(double x); /* NaN if the thread or the library is not initialized */
long ylib_live(void);          /* states and tables that exist */
#ifdef __cplusplus
}
#endif
#endif
