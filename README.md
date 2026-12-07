# ptstate-guidelines

Guidelines for managing per-thread state in C++ libraries and programs, in a form that AI coding agents load
on demand. They also serve human developers.

*Per-thread state* is thread-local data together with the per-thread initialization and finalization that
build and release it: scratch buffers, caches, memory pools, and functions that must be called in every
thread. Such state is easy to get wrong when a library is called from threads that it did not create: the
threads may come from OpenMP, C++ threads, POSIX threads, or a thread pool, may be reused for unrelated work,
and may never end before the process exits. The resulting defects are silent and depend on the compiler, the
OpenMP runtime, and the form of the library.

The guidelines are derived from an experimental study of these configurations (repository
`ptstate-study`; paper in preparation). Each rule points to the findings that support it.

> **Status:** draft, not yet released. The rules may still change with the study.

## Contents

| Path | What it is |
|------|------------|
| [AGENTS.md](AGENTS.md) | the instruction file: how to classify per-thread state and one line for each guideline |
| [skills/ptstate-library](skills/ptstate-library/SKILL.md) | implementing per-thread state inside a library; reference implementation of library-owned state |
| [skills/ptstate-adapter](skills/ptstate-adapter/SKILL.md) | using a library that needs per-thread calls; adapter and thread scope |
| [skills/ptstate-review](skills/ptstate-review/SKILL.md) | checklist for reviewing existing code |
| [skills/ptstate-tests](skills/ptstate-tests/SKILL.md) | test scenarios in which per-thread state fails, with a count of states |
| [evidence.md](evidence.md) | the findings of the study behind each guideline |
| `selftest/` | builds and runs the code of the skills; not meant to be copied into projects |

## Use in a project

1. Append the content of `AGENTS.md` to the instruction file of the project (`AGENTS.md`, `CLAUDE.md`, or
   what the agent in use reads), or reference it from there.
2. Copy the directories under `skills/` to where the agent looks for skills (for example `.claude/skills/`),
   together with `evidence.md`.

An agent that works on code without per-thread state then reads only the short instruction file. The skills
are loaded when a task involves per-thread state.

## Scope

C++ on Linux; OpenMP, C++ threads, POSIX threads, and oneTBB. The code in the skills is standard C++17 and
assumes nothing about the origin of the threads. The rules were validated with the compilers and runtimes
of the study; other platforms are not covered.

## Self-test

```
cd selftest
make check                # default compiler
make check CXX=clang++    # another OpenMP runtime
make check TBB=1          # also oneTBB and the parallel algorithms
```

## License

MIT, see [LICENSE](LICENSE).
