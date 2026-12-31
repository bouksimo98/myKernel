.set IRQ_BASE, 0X20

.section .text

.extern _ZN16InterruptManager15handleInterruptEhj              # Jump to it from assembler

.global _ZN16InterruptManager22IgnoreInterruptRequestEv 

.macro HandleInterruptRequest num                              # start of the macro
.global _ZN16InterruptManager26HandleInterruptRequest\num\()Ev # declare the jump target
_ZN16InterruptManager26HandleInterruptRequest\num\()Ev:
    movb $\num + IRQ_BASE, (interruptnumber)                   # set the interrupt number
    jmp int_bottom                                             # jump to int_bottom function
.endm                                                          # end of the macro

.macro HandleException num                              
.global _ZN16InterruptManager16HandleException\num\()Ev
_ZN16InterruptManager16HandleException\num\()Ev:
    movb $\num, (interruptnumber)                              # set the interrupt number
    jmp int_bottom                                             # jump to int_bottom function
.endm                                                          

HandleInterruptRequest 0x00
HandleInterruptRequest 0x01


int_bottom:
    pusha                                                       # push all the registers
    pushl %ds                                                   # push data segment
    pushl %es
    pushl %fs
    pushl %gs


    push %esp                                                   # push the stack pointer
    push (interruptnumber)                                      # push the interrupt number
    call _ZN16InterruptManager15HandleInterruptEhj              # call the HandleInterrupt method   
    # addl $5, %esp                                             # pop the old pointer and interrupt number      
    movl %eax, %esp                                             # move the return value from the function


    popl %gs                                                   
    popl %fs
    popl %es
    popl %ds
    popa

_ZN16InterruptManager22IgnoreInterruptRequestEv:
    iret

.data
    interruptnumber: .byte 0