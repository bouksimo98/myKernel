#include "printf.h"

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
void printf(char *str, uint8_t color) {
    static uint16_t *VideoMemory = (uint16_t *)0xb8000;
    static uint8_t x = 0, y = 0;

    for (int i = 0; str[i] != '\0'; ++i) {
        switch (str[i]) {
            case '\n':
                y++;
                x = 0;
                break;

            default:
                VideoMemory[80 * y + x] = (color << 8) | str[i];
                x++;
                break;
        }

        if (x >= 80) {
            y++;
            x = 0;
        }

        if (y >= 25) {
            for (y = 0; y < 25; y++) {
                for (x = 0; x < 80; x++) {
                    VideoMemory[80 * y + x] = (color << 8) | ' ';
                }
            }
            x = 0;
            y = 0;
        }
    }
}

void printf(char *str) {
  printf(str, 0x0A); 
}