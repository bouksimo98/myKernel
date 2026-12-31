#ifndef __PORT_H
#define __PORT_H

#include "Types.h"

class Port {
protected:
    uint16_t portnumber;
    Port(uint16_t portnumber);
    ~Port();
};

class Port8Bit : public Port {
public:
    Port8Bit(uint16_t portnumber);
    ~Port8Bit();
    virtual void Write(uint8_t data);
    virtual uint8_t Read();
};

class Port8BitSlow : public Port {
public:
    Port8BitSlow(uint16_t portnumber);
    ~Port8BitSlow();

    /**
     * @brief Writes a byte to the I/O port with an artificial delay.
     *
     * This function sends an 8-bit value to the specified I/O port using the `outb` instruction.
     * It includes a short delay by inserting two dummy jumps after the I/O operation. This delay is
     * useful when writing to ports that require time to settle, such as legacy hardware ports.
     *
     * The delay is implemented using inline assembly with two jump instructions that do not do any
     * real work but consume a few CPU cycles, emulating a "slow" port write.
     *
     * @param data The 8-bit data to write to the I/O port.
     */
    virtual void Write(uint8_t data);
};

class Port16Bit : public Port {
public:
    Port16Bit(uint16_t portnumber);
    ~Port16Bit();

    /**
     * @brief Writes a 16-bit value to the I/O port.
     *
     * This function sends a 16-bit (word-sized) value to the specified I/O port
     * using the `outw` instruction. It's commonly used to communicate with hardware
     * devices that expect 16-bit data transfers, such as certain registers or controllers.
     *
     * @param data The 16-bit value to write to the I/O port.
     */
    virtual void Write(uint16_t data);

    /**
     * @brief Reads a 16-bit value from the I/O port.
     *
     * This function reads a 16-bit (word-sized) value from the specified I/O port
     * using the `inw` instruction. It is typically used to receive data from hardware
     * devices that support word-sized reads.
     *
     * @return The 16-bit value read from the I/O port.
     */
    virtual uint16_t Read();
};

class Port32Bit : public Port {
public:
    Port32Bit(uint16_t portnumber);
    ~Port32Bit();
    virtual void Write(uint32_t data);
    virtual uint32_t Read();
};






















#endif