#include <stdint.h>
#include <stddef.h>

int syscall3(int num, long arg1, long arg2, long arg3) {
    int ret;
    asm volatile ("syscall" : "=a"(ret) : "a"(num), "D"(arg1), "S"(arg2), "d"(arg3) : "rcx", "r11", "memory");
    return ret;
}

#define SYS_WRITE 1
#define SYS_EXIT 60

void _start() {
    int main();
    int ret = main();
    // syscall1(SYS_EXIT, ret);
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
    print("bin boot dev etc home lib mnt opt proc root run sbin srv sys tmp usr var\n");
    return 0;
}
