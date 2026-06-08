CC ?= gcc
CFLAGS ?= -Wall -Wextra -O0 -g
BUILD := build
PROGRAM := $(BUILD)/symbols

.PHONY: all build run symbols relocs broken-link check clean

all: build

build: $(PROGRAM)

$(BUILD)/.dir:
	mkdir -p $(BUILD)
	touch $(BUILD)/.dir

$(BUILD)/main.o: main.c | $(BUILD)/.dir
	$(CC) $(CFLAGS) -c main.c -o $(BUILD)/main.o

$(BUILD)/my_add.o: my_add.c | $(BUILD)/.dir
	$(CC) $(CFLAGS) -c my_add.c -o $(BUILD)/my_add.o

$(PROGRAM): $(BUILD)/main.o $(BUILD)/my_add.o
	$(CC) $(BUILD)/main.o $(BUILD)/my_add.o -o $(PROGRAM)

run: build
	./$(PROGRAM)

symbols: build
	@printf '%s\n' '== nm build/main.o =='
	nm $(BUILD)/main.o
	@printf '%s\n' '== nm build/my_add.o =='
	nm $(BUILD)/my_add.o
	@printf '%s\n' '== nm build/symbols =='
	nm $(PROGRAM) | sed -n '1,120p'

relocs: build
	readelf -r $(BUILD)/main.o
	objdump -dr $(BUILD)/main.o

broken-link: $(BUILD)/main.o
	$(CC) $(BUILD)/main.o -o $(BUILD)/broken_main

check: build
	./check.sh

clean:
	rm -rf $(BUILD)
