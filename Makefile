CC = x86_64-elf-gcc
LD = x86_64-elf-ld

# Fallback to standard gcc if cross-compiler not found
ifeq ($(shell which $(CC) 2>/dev/null),)
	CC = gcc
	LD = ld
endif

CFLAGS = -ffreestanding -fno-builtin -fno-stack-protector -nostdlib -m64 -Iinclude -g
LDFLAGS = -nostdlib -z max-page-size=0x1000

KERNEL_SRCS = kernel/core/boot.S kernel/core/main.c kernel/vfs/vfs.c kernel/fs/tmpfs.c kernel/dev/devfs.c
KERNEL_OBJS = $(KERNEL_SRCS:.c=.o)
KERNEL_OBJS := $(KERNEL_OBJS:.S=.o)

USERLAND_SRCS = userland/init/init.c userland/sh/sh.c userland/coreutils/ls.c userland/coreutils/cat.c userland/coreutils/echo.c
USERLAND_BINS = $(USERLAND_SRCS:.c=)

all: xenux-kernel userland

xenux-kernel: $(KERNEL_OBJS)
	$(LD) $(LDFLAGS) -T linker.ld -o $@ $^

userland: $(USERLAND_BINS)

userland/%: userland/%.c
	$(CC) $(CFLAGS) -o $@ $<

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.S
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(KERNEL_OBJS) xenux-kernel $(USERLAND_BINS)

.PHONY: all clean userland
