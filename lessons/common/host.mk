# host.mk: shared Makefile for the Phase 1 host lessons.
#
# A lesson Makefile sets:
#   PROGS      programs to build, one per <name>.c (e.g. PROGS = where bugs)
#   SRCS_<p>   extra .c files linked into program <p> (optional)
#   TESTS      programs that `make test` runs (optional)
# and then does:  include ../common/host.mk
#
# In lesson 04 you write a Makefile like this from scratch. Until then, read it.

CC       ?= cc
CFLAGS   ?= -std=c11 -Wall -Wextra -g -O0
CPPFLAGS += -I. -I../common
BUILD    ?= build
SAN      := -fsanitize=address,undefined -fno-omit-frame-pointer

.PHONY: all run test asan clean

all: $(addprefix $(BUILD)/,$(PROGS))

# $@ = target, $< = first prerequisite, $* = the part matched by %
$(BUILD)/%: %.c $(wildcard *.h) $(foreach p,$(PROGS),$(SRCS_$(p))) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SANFLAGS) $< $(SRCS_$*) -o $@ $(LDLIBS)

$(BUILD):
	mkdir -p $@

# make run P=where [ARGS="..."]
run: all
	./$(BUILD)/$(P) $(ARGS)

test: all
	@set -e; for t in $(TESTS); do echo "== $$t"; ./$(BUILD)/$$t; done

# Same programs, built with AddressSanitizer + UndefinedBehaviorSanitizer into build/asan/.
# make asan P=bugs ARGS=1
asan:
	$(MAKE) BUILD=build/asan SANFLAGS="$(SAN)" all
	@if [ -n "$(P)" ]; then \
	  ASAN_OPTIONS=detect_stack_use_after_return=1 ./build/asan/$(P) $(ARGS); fi

clean:
	rm -rf build
