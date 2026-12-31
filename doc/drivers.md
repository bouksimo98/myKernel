# Drivers

How the kernel talks to hardware: I/O ports and the screen. Part of the [architecture documentation](architecture.md).

## Hardware ports: `Port` classes

x86 devices are controlled through numbered I/O ports, using the `in` and `out` instructions. Each class wraps one port:

| Class | Access | Used by |
|---|---|---|
| `Port8Bit` | Read and write | Not used yet |
| `Port8BitSlow` | Write, followed by a short delay | PIC setup |
| `Port16Bit` | Read and write | Not used yet |
| `Port32Bit` | Read and write | Not used yet |

The delay gives old chips like the PIC time to process each command.

## Screen output: `printf`

The VGA text screen is an array of 80 × 25 cells at `0xB8000`. Each cell is two bytes: a character and its colour. `printf` writes cells directly and remembers the cursor position between calls. Text is light green by default.

It is used as a debugging aid throughout the kernel, including inside the interrupt handler.

## Known gaps

- **`Port32Bit` uses 8-bit instructions.** It calls `inb` and `outb`, so it transfers only one byte. It should use `inl` and `outl`.
- **`printf` doesn't scroll.** When the screen is full, it clears and starts again at the top.
