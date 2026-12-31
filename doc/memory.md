# Memory

Where the kernel sits in memory, and how it sets up the CPU's memory segments. Part of the [architecture documentation](architecture.md).

There is no paging and no dynamic memory allocation yet.

## Memory layout

`linker.ld` places the kernel at 1 MiB, above the area used by the BIOS and video memory.

| Address | Contents |
|---|---|
| `0x000B8000` | VGA text memory (hardware, outside the kernel) |
| `0x00100000` | Multiboot header, then code (`.text`) |
| After the code | Read-only data, constructor list and initialised data |
| Start of `.bss` | 2 MiB stack, growing downwards from `kernel_stack` |
| Right after the stack | IDT (256 entries × 8 bytes = 2 KiB) and other zeroed variables |

Exact addresses after `0x00100000` change with each build. To see them, run:

```bash
nm -nC mykernel.bin
```

Nothing guards the stack. If it overflows, it overwrites the kernel's own data and code.

The GDT and the `InterruptManager` are local variables of `kernelMain`, so they live on the stack. They stay valid only while `kernelMain` is running, which is one reason it should eventually end in an idle loop instead of returning.

## Segments: `GlobalDescriptorTable`

The CPU requires a table describing the memory segments that code can use. This one has four 8-byte entries:

| Selector | Entry | Range | Access byte |
|---|---|---|---|
| `0x00` | Null (required by the CPU) | – | `0x00` |
| `0x08` | Unused | – | `0x00` |
| `0x10` | Code | 0–64 MiB | `0x9A` (ring 0, executable, readable) |
| `0x18` | Data | 0–64 MiB | `0x92` (ring 0, writable) |

The code and data segments cover the same memory, so segmentation doesn't separate anything: an address in the program is the physical address.

`lgdt` loads the table, but the CPU keeps using the old segments until the segment registers are reloaded. The kernel doesn't do that yet; see [Known gaps](#known-gaps).

## Known gaps

- **Segment registers aren't reloaded after `lgdt`.** GRUB happens to use the same code selector as this kernel (`0x10`), but QEMU's direct boot uses `0x08`, the unused entry here. The first interrupt under `make run-kernel` therefore faults when it tries to return.
