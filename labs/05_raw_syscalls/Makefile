CC ?= gcc
CFLAGS ?= -Wall -Wextra -O0 -g
BUILD := build
SANDBOX := ../sandbox
PROGRAMS := \
	$(BUILD)/demo_write \
	$(BUILD)/demo_getpid \
	$(BUILD)/demo_exit \
	$(BUILD)/demo_open_read_close

.PHONY: all build prepare run strace check clean

all: build

build: prepare $(PROGRAMS)

prepare:
	mkdir -p $(BUILD) $(SANDBOX)
	printf 'Lab 05 input inside labs/sandbox.\n' > $(SANDBOX)/lab05_input.txt

$(BUILD)/raw_syscall.o: raw_syscall.c raw_syscall.h | prepare
	$(CC) $(CFLAGS) -c raw_syscall.c -o $(BUILD)/raw_syscall.o

$(BUILD)/demo_write: demo_write.c $(BUILD)/raw_syscall.o raw_syscall.h
	$(CC) $(CFLAGS) demo_write.c $(BUILD)/raw_syscall.o -o $(BUILD)/demo_write

$(BUILD)/demo_getpid: demo_getpid.c $(BUILD)/raw_syscall.o raw_syscall.h
	$(CC) $(CFLAGS) demo_getpid.c $(BUILD)/raw_syscall.o -o $(BUILD)/demo_getpid

$(BUILD)/demo_exit: demo_exit.c $(BUILD)/raw_syscall.o raw_syscall.h
	$(CC) $(CFLAGS) demo_exit.c $(BUILD)/raw_syscall.o -o $(BUILD)/demo_exit

$(BUILD)/demo_open_read_close: demo_open_read_close.c $(BUILD)/raw_syscall.o raw_syscall.h
	$(CC) $(CFLAGS) demo_open_read_close.c $(BUILD)/raw_syscall.o -o $(BUILD)/demo_open_read_close

run: build
	./$(BUILD)/demo_write
	./$(BUILD)/demo_getpid
	./$(BUILD)/demo_open_read_close

strace: build
	strace -o $(BUILD)/demo_write.strace ./$(BUILD)/demo_write || true
	@sed -n '1,120p' $(BUILD)/demo_write.strace

check: build
	./check.sh

clean:
	rm -rf $(BUILD)
