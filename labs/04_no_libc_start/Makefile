CC ?= gcc
LD ?= ld
BUILD := build
PROGRAM := $(BUILD)/no_libc

.PHONY: all build run readelf objdump gdb check clean

all: build

build: $(PROGRAM)

$(BUILD)/.dir:
	mkdir -p $(BUILD)
	touch $(BUILD)/.dir

$(BUILD)/start.o: start.S | $(BUILD)/.dir
	$(CC) -g -c start.S -o $(BUILD)/start.o

$(PROGRAM): $(BUILD)/start.o
	$(LD) -nostdlib -static -e _start $(BUILD)/start.o -o $(PROGRAM)

run: build
	@set +e; ./$(PROGRAM); status=$$?; printf 'exit status: %s\n' "$$status"

readelf: build
	readelf -h $(PROGRAM)
	readelf -s $(PROGRAM) | grep -E '(_start|Symbol table)' || true

objdump: build
	objdump -d $(PROGRAM)

gdb: build
	gdb ./$(PROGRAM)

check: build
	./check.sh

clean:
	rm -rf $(BUILD)
