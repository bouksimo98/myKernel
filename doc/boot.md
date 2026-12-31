# Boot process

How the kernel goes from the bootloader to `kernelMain`. Part of the [architecture documentation](architecture.md).

## Boot sequence

```mermaid
sequenceDiagram
    participant G as GRUB
    participant L as loader.s
    participant K as kernelMain
    participant D as GlobalDescriptorTable
    participant I as InterruptManager
    G->>L: Jump to loader in 32-bit protected mode
    L->>L: Set up the stack, call global constructors
    L->>K: Call kernelMain
    K->>K: Clear the screen
    K->>D: Construct
    D->>D: Fill in segments, run lgdt
    K->>I: Construct
    I->>I: Fill in IDT, remap PIC, run lidt
    K->>I: Activate
    I->>I: Enable interrupts with sti
    K-->>L: Return
    L->>L: Disable interrupts and halt
```

The bootloader recognises the kernel by its **Multiboot header**: three numbers (magic value, flags, checksum) that must appear near the start of the file. `linker.ld` places them first for that reason. The flags ask the bootloader to align modules to pages and to provide memory information.

The bootloader leaves a magic number in `eax` and the address of its information structure in `ebx`. The loader pushes both as arguments to `kernelMain`, which doesn't use them yet.

## Global constructors

The linker script collects the global constructors between `start_ctors` and `end_ctors`, and `callConstructors` runs through that list. There are no global objects yet, so the list is currently empty.

## Known gaps

- **`kernelMain` returns.** The loader then disables interrupts and halts, so no interrupt is handled in practice.
- **`eax` isn't saved before the constructors run.** Once global constructors exist, they may overwrite the Multiboot magic number. The loader should save it first.
