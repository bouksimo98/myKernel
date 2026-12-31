# Interrupts

How the kernel receives and handles interrupts. Part of the [architecture documentation](architecture.md).

## The interrupt table: `InterruptManager`

This class owns the **Interrupt Descriptor Table (IDT)**, which tells the CPU which function to run for each of 256 interrupt numbers.

| Number | Source | Handler |
|---|---|---|
| `0x00`–`0x1F` | CPU exceptions | Ignored |
| `0x20` | Timer (IRQ 0) | `HandleInterruptRequest0x00` |
| `0x21` | Keyboard (IRQ 1) | `HandleInterruptRequest0x01` |
| `0x22`–`0x2F` | Other hardware (IRQ 2–15) | Ignored |
| `0x30`–`0xFF` | Unused | Ignored |

Hardware interrupts reach the CPU through two **PIC** chips. By default the first one uses numbers that clash with CPU exceptions, so the constructor remaps them to start at `0x20` and `0x28`. It then unmasks every line.

The static pointer `ActiveInterruptManager` records which manager is in charge. It is needed because the CPU enters through a static function, which has no object of its own.

## Interrupt stubs: `interruptstubs.s`

The CPU can't call a C++ method directly: the registers have to be saved first, and the handler must finish with `iret`. The stubs do this in assembly. They refer to C++ methods by their *mangled* names, such as `_ZN16InterruptManager15HandleInterruptEhj`, so renaming a method or changing its parameters means updating the stubs too.

## Handling an interrupt

This is what happens on a timer tick, once the kernel stays running with interrupts enabled:

```mermaid
sequenceDiagram
    participant H as Timer and PIC
    participant C as CPU
    participant S as interruptstubs.s
    participant M as InterruptManager
    H->>C: Interrupt 0x20
    C->>C: Save flags, cs and eip on the stack
    C->>S: Jump to the handler found in the IDT
    S->>S: Store the number, save registers
    S->>M: HandleInterrupt(number, esp)
    M->>M: DoHandleInterrupt
    M->>H: Acknowledge (0x20 to the master PIC)
    M-->>S: Return the stack pointer
    S->>S: Restore registers
    S->>C: iret resumes the interrupted code
```

- **Acknowledging matters:** until the PIC receives its acknowledgement, it holds back further interrupts of the same or lower priority.
- **The stack pointer is passed in and returned:** today the same value comes back. Returning a *different* stack would resume another task, so this is where multitasking could be added later.

## Adding a handler

To handle another hardware interrupt, for example IRQ 12 (the mouse):

1. Add `HandleInterruptRequest 0x0C` to `interruptstubs.s`.
2. Declare `static void HandleInterruptRequest0x0C();` in `interrupts.h`. The name must match the number exactly as written in step 1.
3. Register it for number `0x2C` in the `InterruptManager` constructor.
4. Respond to it in `DoHandleInterrupt`, and acknowledge the slave PIC as well for IRQ 8–15.

## Known gaps

- **Exceptions are ignored with a plain `iret`.** For most faults, that runs the failing instruction again, forever. Some exceptions also push an error code that must be removed first.
- **Some hardware interrupts are never acknowledged.** IRQ 2–15 go to the "ignore" stub, which doesn't notify the PIC. `DoHandleInterrupt` also acknowledges only the master PIC, so handlers for IRQ 8–15 will need to acknowledge the slave too.
- **The keyboard handler doesn't read the key.** The keyboard controller won't send another key until the previous one is read from port `0x60`.
