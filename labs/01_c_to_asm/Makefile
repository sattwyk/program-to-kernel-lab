CC ?= gcc
CFLAGS ?= -Wall -Wextra -g
BUILD := build
PROGRAM := $(BUILD)/c_to_asm

.PHONY: all build run asm objdump check clean

all: build

build: $(PROGRAM) $(BUILD)/main_O0.s $(BUILD)/main_O2.s $(BUILD)/main.o

$(BUILD)/.dir:
	mkdir -p $(BUILD)
	touch $(BUILD)/.dir

$(PROGRAM): main.c | $(BUILD)/.dir
	$(CC) $(CFLAGS) -O0 main.c -o $(PROGRAM)

$(BUILD)/main_O0.s: main.c | $(BUILD)/.dir
	$(CC) $(CFLAGS) -O0 -S main.c -o $(BUILD)/main_O0.s

$(BUILD)/main_O2.s: main.c | $(BUILD)/.dir
	$(CC) $(CFLAGS) -O2 -S main.c -o $(BUILD)/main_O2.s

$(BUILD)/main.o: main.c | $(BUILD)/.dir
	$(CC) $(CFLAGS) -O0 -c main.c -o $(BUILD)/main.o

run: build
	./$(PROGRAM)

asm: build
	@printf '%s\n' '== -O0 assembly =='
	@sed -n '1,180p' $(BUILD)/main_O0.s
	@printf '%s\n' '== -O2 assembly =='
	@sed -n '1,180p' $(BUILD)/main_O2.s

objdump: build
	objdump -dr $(BUILD)/main.o
	objdump -d $(PROGRAM) | sed -n '1,200p'

check: build
	./check.sh

clean:
	rm -rf $(BUILD)
