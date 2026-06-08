CC ?= gcc
CFLAGS ?= -Wall -Wextra -O0 -g
BUILD := build
PROGRAM := $(BUILD)/cpu_sim

.PHONY: all build run check clean

all: build

build: $(PROGRAM)

$(BUILD)/.dir:
	mkdir -p $(BUILD)
	touch $(BUILD)/.dir

$(BUILD)/cpu_sim.o: cpu_sim.c cpu_sim.h | $(BUILD)/.dir
	$(CC) $(CFLAGS) -c cpu_sim.c -o $(BUILD)/cpu_sim.o

$(BUILD)/demo.o: demo.c cpu_sim.h | $(BUILD)/.dir
	$(CC) $(CFLAGS) -c demo.c -o $(BUILD)/demo.o

$(PROGRAM): $(BUILD)/cpu_sim.o $(BUILD)/demo.o
	$(CC) $(BUILD)/cpu_sim.o $(BUILD)/demo.o -o $(PROGRAM)

run: build
	./$(PROGRAM)

check: build
	./check.sh

clean:
	rm -rf $(BUILD)
