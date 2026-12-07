# Per-thread state (ptstate guidelines)

Applies to C++ code that keeps state per thread: `thread_local`, `__thread`, `_Thread_local`,
`#pragma omp threadprivate`, `pthread_key_create`, `tss_create`, `enumerable_thread_specific`, or functions
that must be called in every thread (per-thread init, finalize, cleanup, reset, registration). If the task
touches no such code, ignore this file.

Assume nothing about the threads that call a library: they may come from OpenMP, `std::thread`, pthreads, or
a thread pool, be reused for unrelated work, and never end before the process exits.

**First classify the state.**

1. *Reusable data* (scratch buffers, caches, pools): the content does not affect results. L1–L6, L9, L10.
2. *Data of one API-level thread* (partial results, error state): must not reach the next thread or
   parallel region served by the same OS thread. L7.
3. *Data of one task*: must not be shared with other tasks that the thread runs in the meantime. L7.
4. *Per-thread actions* (registering a thread with a runtime, floating-point mode, locale). L8.

**Libraries**

- L1 Provide functions that take the state as an argument, and create/release functions callable from any thread.
- L2 Hidden state is owned by the library: created at first use, recorded in a registry, released at thread
  exit, and by one process-level `finalize()`. Skill `ptstate-library`.
- L3 `finalize()` is optional and may be called only while no other thread is inside the library. Document both.
- L4 Nothing that must happen may depend on a thread-exit hook (destructors of `thread_local` objects or POSIX keys).
- L5 Destroy nothing during static destruction: tables, registries, and containers of states are never-destroyed objects.
- L6 Exported per-thread init/finalize functions are idempotent and contain no OpenMP construct and no global init.
- L7 No state of an API-level thread or task in thread-local storage; pass it explicitly or reset it at every
  start. Hold no reference into thread-local data across a task scheduling point.
- L8 Set and restore execution state around the library's own computations; register with other runtimes
  within one call or scope, never lazily with the undoing left to thread exit.
- L9 Avoid `threadprivate`, selecting the mechanism by `_OPENMP` in a header, POSIX key destructors, and
  initial-exec TLS in libraries that may be loaded with `dlopen`.
- L10 Assume neither a single copy of the library in the process nor a particular OpenMP runtime; finalize
  before unloading.

**Programs**

- P1 Call required per-thread functions at the start and end of every API-level thread, and of every task
  where threads are out of reach; skip a thread that is already initialized.
- P2 Wrap a library that needs per-thread calls in one adapter over its explicit-state interface. Skill
  `ptstate-adapter`.
- P3 Finalize a library only when all its users are joined or idle; otherwise omit the finalization.
- P4 To end worker threads at a defined point: `omp_pause_resource_all(omp_pause_hard)`, `tbb::finalize`.
- P5 Set rounding mode, signal mask, and similar state in the threads that need it, at the start of each
  region or task.

**Testing**

- T1 Test with more than one OpenMP runtime (GCC and Clang or Intel).
- T2 Test the scenarios in which per-thread state fails. Skill `ptstate-tests`.
- T3 Count created and released states; a leak checker does not report states left in running threads.

To review existing code against these rules, use skill `ptstate-review`. The evidence behind each rule is in
`evidence.md` of the guidelines.
