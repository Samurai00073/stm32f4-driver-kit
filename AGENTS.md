# Engineering instructions

- Target the STM32 NUCLEO-F446RE with freestanding C11, ARM GNU GCC, CMake, Ninja and pinned CMSIS. Keep STM32 HAL out of the build.
- Stop at the firmware foundation until the user reviews it and approves driver development.
- Keep register-independent interfaces in `include/stm32f4/`, implementation in `src/stm32f4/`, and startup and memory layout in `platform/stm32f446re/`. Keep board wiring and application behavior with the board and example.
- Verify register semantics, interrupts, and memory addresses against the target's current ST documentation. Document assumptions and link the relevant references.
- Run a clean build and CTest before publishing. Report measured flash and SRAM usage, and distinguish static checks, CI runs, and physical board tests.
- Keep original code under MIT and preserve upstream license texts and notices. Pin dependencies and document updates.
- Preserve unrelated changes. Commit by engineering scope, exclude generated outputs and credentials, and publish with a normal push without rewriting remote history.
- Request approval before installing missing tools or performing operations that need additional permissions.
