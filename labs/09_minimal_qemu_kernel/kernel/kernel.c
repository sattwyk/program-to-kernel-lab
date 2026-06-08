typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define VGA_TEXT ((volatile u16 *)0xB8000)
#define VGA_COLS 80
#define COM1 0x3F8
#define IDT_ENTRIES 256

struct idt_entry {
    u16 offset_low;
    u16 selector;
    u8 zero;
    u8 type_attr;
    u16 offset_high;
} __attribute__((packed));

struct idt_ptr {
    u16 limit;
    u32 base;
} __attribute__((packed));

extern void isr3_stub(void);

static struct idt_entry idt[IDT_ENTRIES];
static int serial_ready;
static volatile u32 breakpoint_seen;

static void outb(u16 port, u8 value) {
    __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

static void outl(u16 port, u32 value) {
    __asm__ volatile("outl %0, %1" : : "a"(value), "Nd"(port));
}

static u8 inb(u16 port) {
    u8 value;
    __asm__ volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static void serial_init(void) {
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x0B);
    serial_ready = 1;
}

static void serial_putc(char ch) {
    if (!serial_ready) {
        return;
    }

    while ((inb(COM1 + 5) & 0x20) == 0) {
    }
    outb(COM1, (u8)ch);
}

static void serial_write(const char *text) {
    for (u32 i = 0; text[i] != '\0'; i++) {
        serial_putc(text[i]);
    }
}

static void vga_write_line(u32 row, const char *text, u8 color) {
    u32 col = 0;
    while (text[col] != '\0' && col < VGA_COLS) {
        VGA_TEXT[row * VGA_COLS + col] = ((u16)color << 8) | (u8)text[col];
        col++;
    }
}

static void idt_set_gate(u8 vector, void (*handler)(void)) {
    u32 addr = (u32)handler;
    idt[vector].offset_low = (u16)(addr & 0xffff);
    idt[vector].selector = 0x08;
    idt[vector].zero = 0;
    idt[vector].type_attr = 0x8E;
    idt[vector].offset_high = (u16)((addr >> 16) & 0xffff);
}

static void lidt(const struct idt_ptr *ptr) {
    __asm__ volatile("lidt (%0)" : : "r"(ptr));
}

static void idt_init(void) {
    struct idt_ptr ptr;
    idt_set_gate(3, isr3_stub);
    ptr.limit = (u16)(sizeof(idt) - 1);
    ptr.base = (u32)&idt[0];
    lidt(&ptr);
}

void breakpoint_handler(void) {
    breakpoint_seen = 1;
    serial_write("kernel: breakpoint trap reached handler\n");
    vga_write_line(2, "int3 breakpoint trap reached handler", 0x0A);
}

static void qemu_exit_success(void) {
    outl(0xF4, 0x10);
    for (;;) {
        __asm__ volatile("hlt");
    }
}

void kernel_main(u32 multiboot_magic, u32 multiboot_info) {
    (void)multiboot_info;

    serial_init();
    serial_write("kernel: entered kernel_main\n");
    vga_write_line(0, "os-abi-cpu-lab tiny kernel", 0x0F);

    if (multiboot_magic == 0x2BADB002) {
        serial_write("kernel: multiboot magic ok\n");
        vga_write_line(1, "multiboot magic ok", 0x0A);
    } else {
        serial_write("kernel: unexpected multiboot magic\n");
        vga_write_line(1, "unexpected multiboot magic", 0x0C);
    }

    idt_init();
    serial_write("kernel: triggering int3\n");
    __asm__ volatile("int3");

    if (breakpoint_seen) {
        serial_write("kernel: returned after int3\n");
    }

    qemu_exit_success();
}

