# Architecture

This is the overview of how MyKernel is put together. Each topic has its own page with the details. To build and run the kernel, see the [README](../README.md).

## Overview

MyKernel is a single 32-bit program that runs directly on the hardware. Everything runs in ring 0, the CPU's most privileged mode. There are no processes, no user mode, no paging and no dynamic memory allocation.

```mermaid
flowchart TD
    GRUB["GRUB or QEMU"] --> loader["loader.s<br/>entry point and stack"]
    loader --> kernel["kernel.cpp<br/>kernelMain"]
    kernel --> gdt["gdt.cpp<br/>memory segments"]
    kernel --> interrupts["interrupts.cpp<br/>IDT and PIC"]
    stubs["interruptstubs.s<br/>interrupt entry"] --> interrupts
    interrupts --> gdt
    interrupts --> port["port.cpp<br/>hardware ports"]
    interrupts --> printf["printf.cpp<br/>screen output"]
    gdt --> printf
```

An arrow means "starts", "calls" or "uses".

## Topics

| Page | What it covers | Source files |
|---|---|---|
| [Boot process](boot.md) | From the bootloader to `kernelMain` | `loader.s`, `kernel.cpp` |
| [Memory](memory.md) | Memory layout and segments (GDT) | `linker.ld`, `gdt.cpp` |
| [Interrupts](interrupts.md) | IDT, PIC, stubs and adding a handler | `interrupts.cpp`, `interruptstubs.s` |
| [Drivers](drivers.md) | Hardware ports and screen output | `port.cpp`, `printf.cpp` |

Each page ends with its known gaps: design issues to know about before extending that part.

## Build pipeline

```mermaid
flowchart LR
    cpp["*.cpp"] -->|gcc| obj["obj/*.o"]
    asm["*.s"] -->|as| obj
    obj -->|"ld with linker.ld"| bin["mykernel.bin"]
    bin -->|grub-mkrescue| iso["mykernel.iso"]
    bin -->|"make run-kernel"| qemu["QEMU"]
    iso -->|"make run"| qemu
```

Some compiler flags shape how the code must be written:

| Flag | Consequence |
|---|---|
| `-m32` | Generates 32-bit code |
| `-ffreestanding`, `-nostdlib` | No standard library: the kernel provides everything it uses |
| `-fno-exceptions`, `-fno-rtti` | No `throw`, `dynamic_cast` or `typeid`, which need runtime support |
| `-fno-stack-protector`, `-fno-pie` | No stack checks or relocatable code, which need support the kernel doesn't have |
| `-fno-use-cxa-atexit` | Global destructors are never registered or run |

To add a new source file, add its object file to the `objects` list in the `Makefile`, for example `obj/keyboard.o`.
