/******************************************************************************
\Project MyKernel (Writing my own OS)

\Author : Oussama BOUKSIM

\File : kernel.cpp

\Creation date : 12/02/2023

\Copyright (C) 2023 - All rights reserved.
*******************************************************************************/
#include "Types.h"
#include "gdt.h"
#include "interrupts.h"
#include "printf.h"

void clear_screen() {
    unsigned short *VideoMemory = (uint16_t *)0xb8000;
    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 80; x++) {
            VideoMemory[80 * y + x] = (0x0F << 8) | ' ';  // White text on black background
        }
    }
}

typedef void (*constructor)();
extern "C" constructor start_ctors;
extern "C" constructor end_ctors;
extern "C" void callConstructors() {
  for (constructor *i = &start_ctors; i != &end_ctors; i++)
    (*i)();
}

extern "C" void kernelMain(const void *multiboot_structure,
                           uint32_t /*multiboot_magic*/) {
  clear_screen();
  //printf("[Oussama BOUKSIM] Hello World!\n");
  //printf("[Oussama BOUKSIM] Hello World!");

  GlobalDescriptorTable gdt;
  InterruptManager interrupts(&gdt);

  interrupts.Activate();

  //while (1);
}