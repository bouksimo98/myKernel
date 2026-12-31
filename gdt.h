/******************************************************************************
 * Project      : MyKernel (Writing my own OS)
 * Author       : Oussama BOUKSIM
 * File         : gdt.h
 * Created on   : 12/02/2023
 * 
 * Copyright (C) 2023 - All rights reserved.
 ******************************************************************************/
#ifndef __GDT_H
#define __GDT_H

#include "Types.h"

/**
 * @brief Segment descriptor layout (e.g., for GDT entries in x86).
 *
 * This diagram shows the 64-bit layout of a segment descriptor.
 * Each field occupies a specific number of bits in the structure.
 * ```
 *  -------------------------------------------------------------------------
 *  |        |Fl || Li|        |                          |                 |
 *  |  Base  |ag || mi|  Type  |           Base           |      Limit      |
 *  |        |s  || t |        |                          |                 |
 *  |--------|--------|--------|--------|--------|--------|--------|--------|
 *  63      55   51  47       39       31       23       15        7        0
 * ```
 *
 * @note:
 * - "Flags" typically include granularity, size, and long mode bits.
 * - "Limit" specifies the segment size (up to 1MB without granularity).
 * - "Base" is the 32-bit base address of the segment.
 * - "Type" includes access permissions and segment type.
 */
class GlobalDescriptorTable {
public:
  class SegmentDescriptor {
  private:
    uint16_t limit_lo;          // bytes 0-1
    uint16_t base_lo;           // bytes 2-3
    uint8_t base_hi;            // bytes 4
    uint8_t type;               // bytes 5
    uint8_t flags_limit_hi;     // bytes 6
    uint8_t base_vhi;           // bytes 7

  public:
  /**
   * @brief Constructs a segment descriptor for the Global Descriptor Table (GDT).
   *
   * This constructor initializes a GDT segment descriptor with the given base address,
   * limit, and access flags. It handles both 16-bit and 32-bit segments, setting
   * appropriate granularity and size bits. The segment descriptor layout follows the
   * x86 protected mode format and is written directly to memory byte by byte.
   *
   * @param base The 32-bit base address of the segment.
   * @param limit The size of the segment in bytes (adjusted for granularity if needed).
   * @param flags Access and type flags that define segment properties (e.g., present, 
   *        executable, readable/writable, ring level).
   *
   * @note
   * The memory layout is written manually using a `uint8_t*` cast to `this`, since
   * the GDT expects a packed 8-byte structure. This avoids relying on compiler-specific
   * struct packing.
   */
    SegmentDescriptor(uint32_t base, uint32_t limit, uint8_t type);

    /**
   * @brief Retrieves the 32-bit base address from the segment descriptor.
   *
   * Extracts and reconstructs the base address stored across multiple bytes
   * in the descriptor structure.
   *
   * @return The 32-bit base address of the segment.
   */
    uint32_t Base();

    /**
   * @brief Retrieves the segment limit from the descriptor.
   *
   * Extracts and reconstructs the limit value stored across multiple bytes,
   * adjusting for granularity if applicable.
   *
   * @return The effective segment limit in bytes.
   */
    uint32_t Limit();
  };

  SegmentDescriptor nullSegmentSelector;
  SegmentDescriptor unusedSegmentSelector;
  SegmentDescriptor codeSegmentSelector;
  SegmentDescriptor dataSegmentSelector;

  GlobalDescriptorTable(/* args */);
  ~GlobalDescriptorTable();

  uint16_t CodeSegmentSelector();
  uint16_t DataSegmentSelector();
};

#endif