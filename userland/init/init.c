#include <stdint.h>
#include <stddef.h>

// Minimal freestanding C library for userland

int syscall0(int num) {
    int ret;
    asm volatile ("syscall" : "=a"(ret) : "a"(num) : "rcx", "r11", "memory");
    return ret;
}

int syscall1(int num, long arg1) {
    int ret;
    asm volatile ("syscall" : "=a"(ret) : "a"(num), "D"(arg1) : "rcx", "r11", "memory");
    return ret;
}

int syscall2(int num, long arg1, long arg2) {
    int ret;
    asm volatile ("syscall" : "=a"(ret) : "a"(num), "D"(arg1), "S"(arg2) : "rcx", "r11", "memory");
    return ret;
}

int syscall3(int num, long arg1, long arg2, long arg3) {
    int ret;
    asm volatile ("syscall" : "=a"(ret) : "a"(num), "D"(arg1), "S"(arg2), "d"(arg3) : "rcx", "r11", "memory");
    return ret;
}

// Syscall numbers (stub)
#define SYS_EXIT 60
#define SYS_WRITE 1

void _start() {
    int main();
    int ret = main();
    syscall1(SYS_EXIT, ret);
    while(1);
}

size_t strlen(const char *str) {
    size_t len = 0;
    while (str[len]) len++;
    return len;
}

void print(const char *str) {
    syscall3(SYS_WRITE, 1, (long)str, strlen(str));
}

int main() {
    print("Xenux Init (PID 1)\n");
    while(1) {
        // Main loop
    }
    return 0;
}
