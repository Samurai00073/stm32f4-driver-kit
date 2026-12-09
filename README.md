# STM32F4 Driver Kit

Bare-metal Embedded C11 firmware foundation for the STM32 NUCLEO-F446RE
(STM32F446RET6, Cortex-M4). The minimal example exercises reset-time memory
initialization and exposes its result through a debugger watch symbol.
The build uses ARM GNU GCC, CMake, Ninja, and CMSIS headers.

## Build and verify

Use ARM GNU Toolchain for bare-metal targets (`arm-none-eabi-gcc` and
binutils), CMake 3.24+, Ninja, and Python 3.8+. Add the tools to PATH before
starting VS Code on Windows. Open the repository folder, select the
`nucleo-f446re` configure preset in CMake Tools, or run the same preset from
the integrated terminal:

```powershell
cmake --preset nucleo-f446re
cmake --build --preset nucleo-f446re
ctest --preset nucleo-f446re -V
```

The first configure downloads and verifies the pinned CMSIS archives.
Outputs are in `build/nucleo-f446re/`. Use `firmware.elf` for debugging,
`firmware.bin` for programming at `0x08000000`, and `firmware.map` to
inspect placements. The preset also generates `compile_commands.json`.
For a clean verification, configure with `cmake --fresh --preset nucleo-f446re`
and build with `cmake --build --preset nucleo-f446re --clean-first`.

## Project guide

- [Architecture and memory map](docs/foundation.md)
- [NUCLEO-F446RE bring-up and debugger checks](boards/nucleo-f446re/README.md)
- [CMSIS versions and third-party licensing](third_party/README.md)
- [Engineering instructions](AGENTS.md)

Original project code is MIT licensed. The ST-derived vector ordering retains
its Apache-2.0 copyright and license notice. Peripheral driver development
starts after foundation review.
