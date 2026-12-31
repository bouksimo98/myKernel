/******************************************************************************
 * Project      : MyKernel (Writing my own OS)
 * Author       : Oussama BOUKSIM
 * File         : gdt.h
 * Created on   : 03/08/2025
 * 
 * Copyright (C) 2023 - All rights reserved.
 ******************************************************************************/
#ifndef PRINTF_H
#define PRINTF_H

#include "Types.h"

/**
 * @brief Prints a null-terminated string to the screen using direct video memory access.
 *
 * This function writes characters from the provided C-style string (`char* str`)
 * directly to VGA text mode memory at address `0xb8000`. It handles basic newline
 * support (`\n`) and maintains a static cursor position across calls.
 *
 * - Each character is written with its existing attribute byte (color).
 * - The screen is 80x25 characters. When the cursor reaches the end of a line,
 *   it wraps to the next line.
 * - When the screen is full (25 lines), it clears the screen and resets the cursor.
 *
 * @param str The null-terminated string to print to the screen.
 *
 * @note This is a very basic implementation:
 * - It does not support scrolling.
 * - It does not handle special characters other than `\n`.
 * - It assumes text mode VGA is active and video memory is mapped at `0xb8000`.
 * - Static cursor variables mean the function retains state across calls.
 */
void printf(const char* str, uint8_t color);

// default to light green on black
void printf(const char* str);

#endif // PRINTF_H