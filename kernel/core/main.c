#include <xenux/kernel.h>
#include <xenux/vfs.h>

// Multiboot header (minimal)
// This is usually in a separate assembly file or carefully placed section
// For now we assume a bootloader that knows how to load an ELF kernel

void kernel_main() {
    // Initialize subsystems
    kprint("Xenux Kernel Booting...\n");

    // Initialize Memory Management
    // mm_init();

    // Initialize VFS
    // vfs_init();

    // Mount root filesystem
    // vfs_mount("rootfs", "/");

    // Spawn init process
    // process_spawn("/bin/init");

    while(1) {
        // Idle loop
        __asm__ volatile("hlt");
    }
}

void panic(const char *message) {
    kprint("PANIC: ");
    kprint(message);
    while(1) {
        __asm__ volatile("hlt");
    }
}

// Stubs for inb/outb
static inline unsigned char inb(unsigned short port) {
    unsigned char ret;
    __asm__ volatile ( "inb %1, %0" : "=a"(ret) : "Nd"(port) );
    return ret;
}

static inline void outb(unsigned short port, unsigned char val) {
    __asm__ volatile ( "outb %0, %1" : : "a"(val), "Nd"(port) );
}

// Simple UART output for QEMU
void kprint(const char *message) {
    // 0x3F8 is COM1
    unsigned short *uart = (unsigned short *)0xB8000; // VGA buffer for now? Or serial?
    // Let's stick to Serial for QEMU usually.
    // Implementing a very basic serial putc
    while (*message) {
        // Wait for transmit empty
        while ((inb(0x3F8 + 5) & 0x20) == 0);
        outb(0x3F8, *message++);
    }
}
