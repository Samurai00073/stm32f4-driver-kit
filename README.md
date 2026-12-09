# STM32F4 Driver Kit

Bare-metal C11 firmware foundation for the **STM32 NUCLEO-F446RE**
(STM32F446RET6, Cortex-M4). The initial application drives the board's green
user LED (LD2 on PA5) using GPIO registers and a 1 ms SysTick interrupt. Each
edge is scheduled 500 ms apart using the nominal 16 MHz HSI reset clock.
The firmware uses Arm CMSIS Core and ST CMSIS Device headers, with no STM32 HAL
or C runtime library.

## Build and verify

Install Git, ARM GNU Toolchain for bare-metal targets (`arm-none-eabi-gcc`
and binutils), CMake 3.24 or later, Ninja and Python 3.8 or later. Put their
executables on PATH. The first configure downloads pinned, SHA-256-verified
CMSIS 5.9.0 and ST CMSIS Device F4 2.6.10 source archives from GitHub.

From the repository root:

```sh
cmake --preset nucleo-f446re
cmake --build --preset nucleo-f446re
ctest --preset nucleo-f446re
```

Open the repository folder in VS Code and select the `nucleo-f446re`
configure preset in the CMake Tools extension. The preset exports
`build/nucleo-f446re/compile_commands.json` for C/C++ tooling. Run the commands
above from the integrated terminal after any toolchain or firmware change.

| Output in `build/nucleo-f446re/` | Purpose |
| --- | --- |
| `firmware.elf` | Linked image with debug symbols |
| `firmware.bin` | Raw flash image for address `0x08000000` |
| `firmware.map` | Linker placement and symbol report |

## Startup and memory

On reset, the Cortex-M4 loads MSP and the Thumb reset entry from the vector
table in flash. Startup sets VTOR, copies initialized data from flash to SRAM,
clears BSS and calls `main`. The vector table includes all F446 interrupt
slots. Implement an interrupt by defining its handler as a strong symbol;
unhandled exceptions and interrupts enter a debugger-visible loop.

| Region | Start | Size |
| --- | --- | --- |
| Flash | `0x08000000` | 512 KiB |
| SRAM | `0x20000000` | 128 KiB |

The linker reserves 2 KiB at the top of SRAM for the downward-growing main
stack and rejects static sections that overlap it. The firmware assumes the
MCU's reset clock configuration and uses the soft-float ABI. Reset the board
before running the image if a debugger or previous program changed the clocks.

## Board bring-up

Connect the Nucleo's ST-LINK USB port. In STM32CubeProgrammer, connect through
ST-LINK and program `firmware.bin` at `0x08000000` with programming verification
enabled. Reset the board and observe LD2. The expected behavior is approximately
half a second on and half a second off, subject to HSI accuracy.

CTest and GitHub Actions inspect the linked ELF and raw binary for vector
placement, Thumb handler entries, reset entry, image size and the linker
symbols used by startup. These static checks do not exercise the MCU or debug
probe. Physical board behavior has yet to be verified.

References: [NUCLEO-F446RE product page and board documentation](https://www.st.com/en/evaluation-tools/nucleo-f446re.html),
[STM32F446RE device documentation](https://www.st.com/en/microcontrollers-microprocessors/stm32f446re.html).

The project is distributed under Apache-2.0. Fetched CMSIS dependencies retain
their upstream licenses. The interrupt ordering in `firmware/startup.S` is
adapted from ST's GCC startup template at the pinned device revision.
