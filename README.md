# Xenux

Xenux is a derivative experimental OS inspired by UNIX v6, targeting x86_64 architecture.

## Goals

- **Modernization**: Port the historical UNIX v6 kernel to C11 and x86_64.
- **VFS**: Introduce a Virtual Filesystem layer.
- **Freestanding**: Build without dependence on host libc.
- **Structure**: Reorganize into a modern kernel directory structure.

## Differences from UNIX v6

- **Architecture**: x86_64 (vs PDP-11)
- **Language**: C11 (vs K&R C)
- **Filesystem**: VFS abstraction layer
- **Build System**: Modern Makefile

## Building

Xenux uses a standard Makefile. Ensure you have `gcc` (preferably `x86_64-elf-gcc`) and `make` installed.

```bash
make
```

This will produce the `xenux-kernel` binary, which can be booted via QEMU.

## Running

```bash
qemu-system-x86_64 -kernel xenux-kernel -serial stdio
```

## Structure

- `kernel/`: Core kernel source
  - `core/`: Boot and main entry points
  - `vfs/`: Virtual Filesystem implementation
  - `arch/`: Architecture specific code
- `include/xenux/`: Public kernel headers
- `userland/`: User space utilities (init, sh, etc.)
- `legacy/`: Original UNIX v6 source (for reference)
