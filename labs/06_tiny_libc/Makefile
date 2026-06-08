CC ?= gcc
CFLAGS ?= -Wall -Wextra -O0 -g
AR ?= ar
BUILD := build
SANDBOX := ../sandbox
LIB := $(BUILD)/libtiny.a
OBJS := \
	$(BUILD)/tiny_syscall.o \
	$(BUILD)/tiny_errno.o \
	$(BUILD)/tiny_write.o \
	$(BUILD)/tiny_exit.o \
	$(BUILD)/tiny_open.o \
	$(BUILD)/tiny_string.o

.PHONY: all build prepare run symbols check clean

all: build

build: prepare $(LIB) $(BUILD)/demo $(BUILD)/errno_probe $(BUILD)/exit_probe

prepare:
	mkdir -p $(BUILD) $(SANDBOX)
	printf 'Lab 06 input inside labs/sandbox.\n' > $(SANDBOX)/lab06_input.txt

$(BUILD)/%.o: tiny_libc/%.c tiny_libc/tiny_syscall.h | prepare
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB): $(OBJS)
	$(AR) rcs $(LIB) $(OBJS)

$(BUILD)/demo: demo.c $(LIB)
	$(CC) $(CFLAGS) demo.c $(LIB) -o $(BUILD)/demo

$(BUILD)/errno_probe: errno_probe.c $(LIB)
	$(CC) $(CFLAGS) errno_probe.c $(LIB) -o $(BUILD)/errno_probe

$(BUILD)/exit_probe: exit_probe.c $(LIB)
	$(CC) $(CFLAGS) exit_probe.c $(LIB) -o $(BUILD)/exit_probe

run: build
	./$(BUILD)/demo

symbols: build
	nm $(LIB)
	objdump -d $(LIB) | sed -n '1,220p'

check: build
	./check.sh

clean:
	rm -rf $(BUILD)
