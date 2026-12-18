# ptstate-guidelines

![Language: C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Platform: Linux](https://img.shields.io/badge/Platform-Linux-555555?logo=linux&logoColor=white)
![Format: AGENTS.md | Agent Skills](https://img.shields.io/badge/Format-AGENTS.md_%7C_Agent_Skills-2496ED)
[![License: MIT-0](https://img.shields.io/badge/License-MIT--0-yellow)](LICENSE)
![Focus: Per-thread state | Threading APIs | AI coding agents](https://img.shields.io/badge/Focus-Per--thread_state_%7C_Threading_APIs_%7C_AI_coding_agents-8A2BE2)

Guidelines for managing per-thread state in C++ libraries and programs, in a form that AI coding agents load
on demand. They also serve human developers.

*Per-thread state* is thread-local data together with the per-thread initialization and finalization that
build and release it: scratch buffers, caches, memory pools, and functions that must be called in every
thread. Such state is easy to get wrong when a library is called from threads that it did not create: the
threads may come from OpenMP, C++ threads, POSIX threads, or a thread pool, may be reused for unrelated work,
and may never end before the process exits. The resulting defects are silent and depend on the compiler, the
OpenMP runtime, and the form of the library.

The guidelines are derived from an experimental study of these configurations (see
[Related projects](#related-projects)). Each rule points to the findings that support it.

**Versions.** Version 0.1 (tag `v0.1`) is the one evaluated with coding agents in the paper (see below);
later versions add to it and correct it, as their commit messages state.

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

The guidelines are plain Markdown and standard C++ and are not tied to a particular agent or model. The
instruction file follows the `AGENTS.md` convention, and each skill is a directory with a `SKILL.md` file in
the Agent Skills format (a `name` and a `description` in the header, instructions below, code next to it).

1. Append the content of `AGENTS.md` to the instruction file that the agent in use reads (`AGENTS.md` for
   most agents; some read a file of their own name), or reference it from there.
2. Copy the directories under `skills/`, together with `evidence.md`, to where the agent looks for skills;
   see its documentation for the location.
3. For an agent without a skill mechanism, copy the directories anywhere in the project and add their path to
   the instruction file. The agent then opens `SKILL.md` of the skill that a rule names, as an ordinary file.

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

Besides the test scenarios of `skills/ptstate-tests`, it checks the thread scope of the adapter skill and the
limit of the library-owned state stated in the library skill (a state created after the thread's `Owner`
object was destroyed is released only by `finalize()`).

## Related projects

- [ptstate-study](https://github.com/DanielLangr/ptstate-study) — the experimental study from whose results
  the guidelines are derived: its libraries, programs, experiment scripts, results, and the registry of
  findings to which `evidence.md` refers.

## Publication and citing

The guidelines and the study behind them are described in the following paper, which is under review:

> D. Langr, "Managing Per-Thread State in C++ Across Threading APIs and Implementations: An Experimental Study
> and Guidelines."

The reference will be given here once the paper is available.

<!-- After posting the preprint: add its reference (arXiv identifier, year, DOI 10.48550/arXiv.<id>) and a
     BibTeX entry as in the study repository; after publication: the journal reference; and the DOI of the
     archived versions of this repository (Zenodo). -->

## License

MIT No Attribution (MIT-0), see [LICENSE](LICENSE). The instruction file, the skills, and their code may be
copied into other projects and adapted there without a copyright notice. If the guidelines are useful in your
work, please cite the paper above.
