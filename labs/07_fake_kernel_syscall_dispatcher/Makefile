CC ?= gcc
CFLAGS ?= -Wall -Wextra -O0 -g
BUILD := build
PROGRAM := $(BUILD)/fake_syscall

.PHONY: all build run objdump check clean

all: build

build: $(PROGRAM)

$(BUILD)/.dir:
	mkdir -p $(BUILD)
	touch $(BUILD)/.dir

$(BUILD)/fake_kernel.o: fake_kernel.c abi.h | $(BUILD)/.dir
	$(CC) $(CFLAGS) -c fake_kernel.c -o $(BUILD)/fake_kernel.o

$(BUILD)/fake_user_program.o: fake_user_program.c abi.h | $(BUILD)/.dir
	$(CC) $(CFLAGS) -c fake_user_program.c -o $(BUILD)/fake_user_program.o

$(PROGRAM): $(BUILD)/fake_kernel.o $(BUILD)/fake_user_program.o
	$(CC) $(BUILD)/fake_kernel.o $(BUILD)/fake_user_program.o -o $(PROGRAM)

run: build
	./$(PROGRAM)

objdump: build
	objdump -dr $(BUILD)/fake_user_program.o
	objdump -d $(PROGRAM) | sed -n '1,220p'

check: build
	./check.sh

clean:
	rm -rf $(BUILD)
