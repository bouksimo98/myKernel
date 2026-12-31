# MyKernel

A small 32-bit x86 kernel written from scratch in C++ and assembly, as a way to learn how operating systems work.

It boots through GRUB, or directly in QEMU, and runs without a standard library or any other operating system underneath. So far it sets up its own memory segments and interrupt table, and prints to the screen by writing to video memory.

## Features

- **Multiboot boot:** any Multiboot loader, such as GRUB, can start the kernel.
- **Freestanding C++:** no standard library, exceptions or RTTI. Global constructors are called by the kernel itself.
- **Global Descriptor Table (GDT):** flat code and data segments, 64 MiB each.
- **Interrupt Descriptor Table (IDT):** 256 entries, with handlers for the timer (IRQ 0) and keyboard (IRQ 1) lines.
- **Interrupt controller (PIC) setup:** hardware interrupts are remapped to `0x20`–`0x2F`, away from the CPU's exceptions.
- **Port I/O classes:** C++ wrappers for talking to hardware ports.
- **Text output:** a minimal `printf` for the 80×25 VGA text screen, with colour and line wrapping.

See [Status and limitations](#status-and-limitations) for what doesn't work yet.

## Quick start

You need Linux, or Windows with WSL. On Ubuntu or Debian, install the tools:

```bash
sudo apt-get install make g++ binutils libc6-dev-i386 \
                     grub-pc-bin grub-common xorriso mtools qemu-system-x86
```

Get the code:

```bash
git clone https://github.com/bouksimo98/MyKernel.git
cd MyKernel
```

Then build and boot it:

| Your system | Command |
|---|---|
| Linux desktop | `make run QEMU=qemu-system-i386` |
| Windows with WSL | `make run` |

On WSL, `make run` uses QEMU for Windows, because Linux QEMU may not be able to open a window there. Install it on Windows and add its folder (usually `C:\Program Files\qemu`) to your `PATH`.

A QEMU window opens and fills with debug messages, ending with `InterruptManager::Activate`. The kernel then halts, which is expected for now.

## Make targets

| Command | What it does |
|---|---|
| `make` | Builds the kernel, `mykernel.bin` |
| `make mykernel.iso` | Builds a bootable CD image with GRUB |
| `make run` | Builds the ISO and boots it in QEMU |
| `make run-kernel` | Boots `mykernel.bin` directly in QEMU, without an ISO |
| `make clean` | Removes everything the build created |
| `make install` | Copies the kernel to `/boot` (uses `sudo`; you must add a GRUB entry yourself) |

The run targets use `qemu-system-i386.exe` by default. Set `QEMU=...` to use another one.

## How it boots

1. **GRUB** finds the Multiboot header in `loader.s` and loads the kernel at the 1 MiB mark, in 32-bit protected mode.
2. **`loader`** sets up a 2 MiB stack, runs the global constructors and calls `kernelMain`.
3. **`kernelMain`** clears the screen, then creates the GDT and the interrupt manager.
4. **`InterruptManager`** fills in the IDT, remaps the PIC and loads the table with `lidt`.
5. **`Activate()`** turns interrupts on with `sti`.
6. `kernelMain` returns, and the loader turns interrupts off and halts the CPU.

When a hardware interrupt arrives, a stub in `interruptstubs.s` saves the registers and calls `InterruptManager::HandleInterrupt`. That acknowledges the interrupt, and the stub then restores the registers and returns to the interrupted code.

For diagrams, the memory layout and design details, see [doc/architecture.md](doc/architecture.md).

## Project structure

| File | Purpose |
|---|---|
| `loader.s` | Multiboot header, stack and entry point |
| `linker.ld` | Memory layout of the kernel |
| `kernel.cpp` | `kernelMain` and the global constructor calls |
| `gdt.h`, `gdt.cpp` | Global Descriptor Table |
| `interrupts.h`, `interrupts.cpp` | IDT, PIC setup and interrupt handling |
| `interruptstubs.s` | Low-level interrupt entry and exit |
| `port.h`, `port.cpp` | Hardware port access |
| `printf.h`, `printf.cpp` | VGA text output |
| `Types.h` | Fixed-size integer types |
| `Makefile` | Build and run commands |

## Status and limitations

This is an early learning project, not a usable operating system.

- **No idle loop:** the `while (1);` at the end of `kernelMain` is commented out, so the kernel halts before it can handle interrupts. With the loop enabled, each timer tick prints `INTERRUPT`.
- **Interrupts need GRUB:** with the loop enabled, use `make run`. Under `make run-kernel` the first timer interrupt causes a protection fault, because the kernel doesn't reload its segment registers after loading the GDT.
- **No keyboard input:** the keyboard handler doesn't read the pressed key.
- **No CPU exception handling:** exceptions are ignored rather than reported.
- **32-bit ports are incomplete:** `Port32Bit` still uses 8-bit instructions (`inb`/`outb`).
- **Basic `printf`:** no format specifiers such as `%d`, and the screen clears instead of scrolling when full.

### Next steps

- [ ] Reload the segment registers after `lgdt`
- [ ] Enable the idle loop
- [ ] Read keys from the keyboard
- [ ] Report CPU exceptions
- [ ] Use `inl`/`outl` in `Port32Bit`
- [ ] Add number formatting and scrolling to `printf`

## Troubleshooting

| Problem | Fix |
|---|---|
| `gtk initialization failed` | Linux QEMU can't open a window. On WSL, use `make run` with QEMU for Windows. |
| `qemu-system-i386.exe: not found` | On Linux, add `QEMU=qemu-system-i386`. On WSL, add the Windows QEMU folder to your `PATH`. |
| `grub-mkrescue` reports that `mformat` is missing | `sudo apt-get install mtools` |
| The mouse is stuck in the QEMU window | Press `Ctrl+Alt+G` |

## Learn more

- [OSDev Wiki](https://wiki.osdev.org/)
- [Multiboot specification](https://www.gnu.org/software/grub/manual/multiboot/multiboot.html)
- [Intel 64 and IA-32 software developer manuals](https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html)

## Author

Oussama BOUKSIM

Copyright (C) 2023. All rights reserved.
