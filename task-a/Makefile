# Task A build file. Run "make" in this folder (Linux: Kali or WSL).
# It builds four programs into build/:
#   order_vulnerable       the flawed program, normal build
#   order_vulnerable_asan  the flawed program with AddressSanitizer
#   order_fixed            the fixed program, hardened build
#   order_fixed_asan       the fixed program with AddressSanitizer

CC = gcc

# Warnings on for every build.
WARN = -Wall -Wextra

# Vulnerable build: -O0 keeps the code close to the source, so the demo is stable.
VULN_FLAGS = $(WARN) -O0 -g

# Fixed build: warnings become errors, plus common hardening flags.
# _FORTIFY_SOURCE adds checks to some library calls.
# -fstack-protector-strong adds a stack canary (a guard value) to more functions.
FIXED_FLAGS = $(WARN) -Werror -O2 -g -D_FORTIFY_SOURCE=2 -fstack-protector-strong

# Test builds: AddressSanitizer and UndefinedBehaviorSanitizer report bad memory use.
ASAN_FLAGS = $(WARN) -O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer

BUILD = build

all: $(BUILD)/order_vulnerable $(BUILD)/order_vulnerable_asan \
     $(BUILD)/order_fixed $(BUILD)/order_fixed_asan

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/order_vulnerable: src/order_vulnerable.c | $(BUILD)
	$(CC) $(VULN_FLAGS) -o $@ $<

$(BUILD)/order_vulnerable_asan: src/order_vulnerable.c | $(BUILD)
	$(CC) $(ASAN_FLAGS) -o $@ $<

$(BUILD)/order_fixed: src/order_fixed.c | $(BUILD)
	$(CC) $(FIXED_FLAGS) -o $@ $<

$(BUILD)/order_fixed_asan: src/order_fixed.c | $(BUILD)
	$(CC) $(ASAN_FLAGS) -o $@ $<

test: all
	python3 -m pytest -v tests

clean:
	rm -rf $(BUILD)

.PHONY: all test clean
