# Self-test of the code in skills/: builds the reference library, the adapter, and the scope with the test
# scenarios and runs every scenario. Not meant to be copied into projects.
#
#   make check                 with the default compiler
#   make check CXX=clang++     another compiler and OpenMP runtime (guideline T1)
#   make check OPENMP=-qopenmp the option that enables OpenMP, if it is not -fopenmp
#   make check TBB=1           also the scenarios with oneTBB and the parallel algorithms
#   make check RUN=valgrind    run every scenario under a memory checker
#
# The binaries go to build/ (ignored by Git); use another B= to keep several builds.

CXX ?= c++
CXXFLAGS ?= -std=c++17 -O2 -g -Wall -Wextra
OPENMP ?= -fopenmp
RUN ?=
B ?= build
S := ../skills
# FLAGS, not CXXFLAGS, is extended here, so that CXXFLAGS given on the command line does not drop the rest.
FLAGS := $(CXXFLAGS) $(OPENMP)
ifdef TBB
FLAGS += -DPTSTATE_TEST_TBB
LDLIBS += -ltbb
endif
LDLIBS += -pthread

BINS := $B/scen_mylib $B/scen_adapter $B/scen_scope $B/scope_test $B/late_state_test

all: $(BINS)

$B:
	mkdir -p $B

$B/scen_mylib: $S/ptstate-tests/scenarios.cpp $S/ptstate-tests/config_example.hpp $S/ptstate-library/mylib.cpp $S/ptstate-library/mylib.hpp | $B
	$(CXX) $(FLAGS) -I$S/ptstate-library -I$S/ptstate-tests -DPTSTATE_TEST_CONFIG='"config_example.hpp"' \
	  $S/ptstate-tests/scenarios.cpp $S/ptstate-library/mylib.cpp -o $@ $(LDLIBS)

$B/scen_adapter: $S/ptstate-tests/scenarios.cpp config_adapter.hpp $S/ptstate-adapter/adapter.cpp $S/ptstate-adapter/adapter.hpp xlib.cpp xlib.h | $B
	$(CXX) $(FLAGS) -I. -I$S/ptstate-adapter -DPTSTATE_TEST_CONFIG='"config_adapter.hpp"' \
	  $S/ptstate-tests/scenarios.cpp $S/ptstate-adapter/adapter.cpp xlib.cpp -o $@ $(LDLIBS)

$B/scen_scope: $S/ptstate-tests/scenarios.cpp config_scope.hpp ylib.cpp ylib.h | $B
	$(CXX) $(FLAGS) -I. -DPTSTATE_TEST_CONFIG='"config_scope.hpp"' \
	  $S/ptstate-tests/scenarios.cpp ylib.cpp -o $@ $(LDLIBS)

$B/scope_test: scope_test.cpp $S/ptstate-adapter/thread_scope.hpp ylib.cpp ylib.h | $B
	$(CXX) $(FLAGS) -I. -I$S/ptstate-adapter scope_test.cpp ylib.cpp -o $@ $(LDLIBS)

$B/late_state_test: late_state_test.cpp $S/ptstate-library/mylib.cpp $S/ptstate-library/mylib.hpp | $B
	$(CXX) $(FLAGS) -I$S/ptstate-library late_state_test.cpp $S/ptstate-library/mylib.cpp -o $@ $(LDLIBS)

check: all
	@fail=0; \
	for b in $B/scen_mylib $B/scen_adapter $B/scen_scope; do \
	  for s in $$($$b --list); do \
	    timeout 120 $(RUN) $$b $$s >$B/out.txt 2>&1; r=$$?; \
	    if [ $$r -eq 0 ]; then echo "ok    $$b $$s"; else echo "FAIL  $$b $$s (status $$r)"; cat $B/out.txt; fail=1; fi; \
	  done; \
	done; \
	for t in $B/scope_test $B/late_state_test; do \
	  if timeout 120 $(RUN) $$t; then echo "ok    $$t"; else echo "FAIL  $$t"; fail=1; fi; \
	done; \
	exit $$fail

.PHONY: all check
