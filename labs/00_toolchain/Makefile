CC ?= gcc
CFLAGS ?= -Wall -Wextra -O0 -g
BUILD := build
PROGRAM := $(BUILD)/hello

.PHONY: all build run asm objdump readelf strace gdb check clean

all: build

build: $(PROGRAM)

$(BUILD)/.dir:
	mkdir -p $(BUILD)
	touch $(BUILD)/.dir

$(PROGRAM): hello.c | $(BUILD)/.dir
	$(CC) $(CFLAGS) hello.c -o $(PROGRAM)

run: build
	./$(PROGRAM)

asm: $(BUILD)/hello.s

$(BUILD)/hello.s: hello.c | $(BUILD)/.dir
	$(CC) $(CFLAGS) -S hello.c -o $(BUILD)/hello.s
	@sed -n '1,120p' $(BUILD)/hello.s

objdump: build
	objdump -d $(PROGRAM) | sed -n '1,160p'

readelf: build
	readelf -h $(PROGRAM)
	readelf -s $(PROGRAM) | sed -n '1,80p'

strace: build
	strace -o $(BUILD)/hello.strace ./$(PROGRAM)
	@sed -n '1,120p' $(BUILD)/hello.strace

gdb: build
	gdb ./$(PROGRAM)

check: build
	./check.sh

clean:
	rm -rf $(BUILD)
