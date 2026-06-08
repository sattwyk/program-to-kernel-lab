CC ?= gcc
CFLAGS ?= -Wall -Wextra -O0 -g
BUILD := build
PROGRAM := $(BUILD)/use_libc
SANDBOX := ../sandbox

.PHONY: all build prepare run ldd dynamic imports strace check clean

all: build

build: prepare $(PROGRAM)

prepare:
	mkdir -p $(BUILD) $(SANDBOX)
	printf 'This file lives inside labs/sandbox.\n' > $(SANDBOX)/lab03_input.txt

$(PROGRAM): use_libc.c | prepare
	$(CC) $(CFLAGS) use_libc.c -o $(PROGRAM)

run: build
	./$(PROGRAM)

ldd: build
	ldd $(PROGRAM)

dynamic: build
	readelf -d $(PROGRAM)

imports: build
	@printf '%s\n' '== nm -D =='
	nm -D $(PROGRAM) | sed -n '1,120p'
	@printf '%s\n' '== objdump -T =='
	objdump -T $(PROGRAM) | sed -n '1,160p'

strace: build
	strace -o $(BUILD)/use_libc.strace -e trace=open,openat,read,write,close,brk,mmap,munmap ./$(PROGRAM)
	@sed -n '1,160p' $(BUILD)/use_libc.strace

check: build
	./check.sh

clean:
	rm -rf $(BUILD)

