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

### Segment descriptor layout

Each entry is a 64-bit segment descriptor. The base and limit are split into pieces, a leftover from older x86 processors:

<table>
  <tr>
    <th>Bits</th>
    <th align="center">63–56</th>
    <th align="center">55–52</th>
    <th align="center">51–48</th>
    <th align="center">47–40</th>
    <th align="center">39–32</th>
  </tr>
  <tr>
    <th>Upper half</th>
    <td align="center">Base<br/>31–24</td>
    <td align="center">Flags</td>
    <td align="center">Limit<br/>19–16</td>
    <td align="center">Access byte</td>
    <td align="center">Base<br/>23–16</td>
  </tr>
  <tr>
    <th>Bits</th>
    <th align="center" colspan="3">31–16</th>
    <th align="center" colspan="2">15–0</th>
  </tr>
  <tr>
    <th>Lower half</th>
    <td align="center" colspan="3">Base<br/>15–0</td>
    <td align="center" colspan="2">Limit<br/>15–0</td>
  </tr>
</table>

These are the values used by this kernel:

| Field | Size | Code segment | Data segment | Meaning |
|---|---|---|---|---|
| Base | 32 bits | `0x00000000` | `0x00000000` | Address where the segment starts |
| Limit | 20 bits | `0x03FFF` | `0x03FFF` | Last 4 KiB block of the segment, giving 64 MiB |
| Access byte | 8 bits | `0x9A` | `0x92` | Privilege level and kind of segment |
| Flags | 4 bits | `0xC` | `0xC` | Limit unit and 16-bit or 32-bit mode |
| **Whole entry** | **64 bits** | `0x00C09A0000003FFF` | `0x00C0920000003FFF` | |

The access byte and flags are made of smaller settings:

| Part | Bit | Name | Code | Data | Meaning |
|---|---|---|---|---|---|
| Access byte | 47 | Present | 1 | 1 | The segment can be used |
| | 46–45 | Privilege level | 0 | 0 | Ring 0, the kernel's level |
| | 44 | Descriptor type | 1 | 1 | Code or data, not a system segment |
| | 43 | Executable | 1 | 0 | 1 for code, 0 for data |
| | 42 | Direction / conforming | 0 | 0 | Normal data growth; code runs only at its own privilege level |
| | 41 | Readable / writable | 1 | 1 | Code can be read; data can be written |
| | 40 | Accessed | 0 | 0 | Set by the CPU when the segment is used |
| Flags | 55 | Granularity | 1 | 1 | Limit counts 4 KiB blocks, not bytes |
| | 54 | Size | 1 | 1 | 32-bit segment |
| | 53 | Long mode | 0 | 0 | Not 64-bit code |
| | 52 | Available | 0 | 0 | Free for the kernel to use |

The `SegmentDescriptor` class in `gdt.cpp` packs and unpacks these fields.

### Loading the table

`lgdt` loads the table, but the CPU keeps using the old segments until the segment registers are reloaded. The kernel doesn't do that yet; see [Known gaps](#known-gaps).

## Known gaps

- **Segment registers aren't reloaded after `lgdt`.** GRUB happens to use the same code selector as this kernel (`0x10`), but QEMU's direct boot uses `0x08`, the unused entry here. The first interrupt under `make run-kernel` therefore faults when it tries to return.
