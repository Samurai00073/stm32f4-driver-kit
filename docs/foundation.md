# Firmware foundation

The Cortex-M4 loads the initial main stack pointer and Thumb reset entry
from flash at boot. Startup masks interrupts, points VTOR at the linked
flash vector table, copies initialized data into SRAM, clears BSS, and calls
`main`. It uses a 512-byte-aligned vector table with 16 core and 97 external
entries. Reserved entries are zero, and named handlers default to a loop
through weak aliases that a strong application handler can override.

The target uses Thumb and the soft-float ABI and leaves the hardware reset
clock configuration in place. It links without a C runtime library or STM32
HAL. The startup check reads a volatile initialized word in SRAM and a
zero-initialized status word before recording the result. Volatile accesses
prevent the compiler from replacing the memory reads with constants.

## STM32F446RE memory

| Region | First address | Last address | Capacity |
| --- | --- | --- | --- |
| Main flash | `0x08000000` | `0x0807FFFF` | 512 KiB |
| SRAM1 | `0x20000000` | `0x2001BFFF` | 112 KiB |
| SRAM2 | `0x2001C000` | `0x2001FFFF` | 16 KiB |

The linker treats SRAM1 and SRAM2 as contiguous and reserves the top 2 KiB
for the descending main stack. The initial stack pointer is the exclusive
upper bound, `0x20020000`. The link checks vector placement and rejects
static allocation that overlaps the reserved stack. The separate backup
SRAM is outside this layout.

The part capacity and SRAM ranges are documented in DS10693 Rev 11,
section 3.6 and Figure 15. RM0390 Rev 9 documents the boot memory map and
flash sectors 0–7, including the final address of sector 7.

- [STM32F446xC/E datasheet DS10693](https://www.st.com/resource/en/datasheet/stm32f446re.pdf)
- [STM32F446 reference manual RM0390](https://www.st.com/resource/en/reference_manual/DM00135183.pdf)

## Verification

CTest inspects the ELF, linker symbols, and the raw image. It checks the
reset entry, all vector slots, flash and SRAM placement, stack reservation,
the initialized data probe in the binary, and the status symbol in BSS.
The flash figure includes vectors, code, padding and initialized-data bytes.
The SRAM figure measures static allocation and reports the stack reserve
separately. These are static checks. The board procedure is documented
separately for physical validation.
