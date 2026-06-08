CC ?= gcc
LD ?= ld
QEMU ?= qemu-system-i386
BUILD := build
KERNEL := $(BUILD)/kernel.elf
CFLAGS := -m32 -ffreestanding -fno-stack-protector -fno-pic -O2 -Wall -Wextra -g
ASFLAGS := -m32 -ffreestanding -g
LDFLAGS := -m elf_i386 -nostdlib -T linker.ld

.PHONY: all build inspect run-qemu debug-qemu check clean

all: build

build: $(KERNEL)

$(BUILD)/.dir:
	mkdir -p $(BUILD)
	touch $(BUILD)/.dir

$(BUILD)/boot.o: boot/boot.S | $(BUILD)/.dir
	$(CC) $(ASFLAGS) -c boot/boot.S -o $(BUILD)/boot.o

$(BUILD)/kernel.o: kernel/kernel.c | $(BUILD)/.dir
	$(CC) $(CFLAGS) -c kernel/kernel.c -o $(BUILD)/kernel.o

$(KERNEL): $(BUILD)/boot.o $(BUILD)/kernel.o linker.ld
	$(LD) $(LDFLAGS) $(BUILD)/boot.o $(BUILD)/kernel.o -o $(KERNEL)

inspect: build
	file $(KERNEL)
	readelf -h $(KERNEL)
	readelf -S $(KERNEL) | sed -n '1,120p'
	nm $(KERNEL) | sed -n '1,120p'
	objdump -d $(KERNEL) | sed -n '1,220p'

run-qemu: build
	@command -v $(QEMU) >/dev/null || { echo "missing $(QEMU); use docker/Dockerfile or install qemu-system-x86"; exit 1; }
	@set +e; \
	$(QEMU) -kernel $(KERNEL) -serial stdio -display none -no-reboot \
		-device isa-debug-exit,iobase=0xf4,iosize=0x04; \
	status=$$?; \
	if [ "$$status" -eq 33 ]; then \
		echo "QEMU exited through isa-debug-exit"; \
		exit 0; \
	fi; \
	exit "$$status"

debug-qemu: build
	@command -v $(QEMU) >/dev/null || { echo "missing $(QEMU); use docker/Dockerfile or install qemu-system-x86"; exit 1; }
	$(QEMU) -kernel $(KERNEL) -serial stdio -display none -no-reboot -s -S

check: build
	./check.sh

clean:
	rm -rf $(BUILD)
