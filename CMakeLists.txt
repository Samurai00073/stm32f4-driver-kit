cmake_minimum_required(VERSION 3.24)
project(stm32f4_driver_kit LANGUAGES C ASM)

include(CTest)
include(third_party/cmsis.cmake)

set(architecture -mcpu=cortex-m4 -mthumb -mfloat-abi=soft)
set(linker_script "${CMAKE_CURRENT_SOURCE_DIR}/platform/stm32f446re/stm32f446re.ld")

add_executable(firmware
  platform/stm32f446re/startup.S
  src/stm32f4/startup_status.c
  src/stm32f4/rcc.c
  src/stm32f4/gpio.c
  examples/minimal/main.c
)
set_target_properties(firmware PROPERTIES
  SUFFIX ".elf"
  C_STANDARD 11
  C_STANDARD_REQUIRED YES
  C_EXTENSIONS NO
  LINK_DEPENDS "${linker_script}"
)
target_include_directories(firmware PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/include"
  "${CMAKE_CURRENT_SOURCE_DIR}/boards/nucleo-f446re/include"
)
target_include_directories(firmware SYSTEM PRIVATE
  "${cmsis_core_SOURCE_DIR}/CMSIS/Core/Include"
  "${cmsis_device_SOURCE_DIR}/Include"
)
target_compile_definitions(firmware PRIVATE STM32F446xx)
target_compile_options(firmware PRIVATE
  ${architecture}
  $<$<COMPILE_LANGUAGE:C>:-ffreestanding;-ffunction-sections;-fdata-sections;-Wall;-Wextra;-Wpedantic;-Werror>
)
target_link_options(firmware PRIVATE
  ${architecture}
  -nostdlib
  -T "${linker_script}"
  LINKER:--gc-sections,--build-id=none,--fatal-warnings
  "LINKER:-Map,${CMAKE_CURRENT_BINARY_DIR}/firmware.map"
)

add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/firmware.bin"
  COMMAND "${CMAKE_OBJCOPY}" -O binary "$<TARGET_FILE:firmware>" firmware.bin
  DEPENDS firmware
  VERBATIM
)
add_custom_target(firmware_image ALL DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/firmware.bin")
add_custom_command(TARGET firmware POST_BUILD
  COMMAND "${ARM_SIZE}" "$<TARGET_FILE:firmware>"
  VERBATIM
)

if(BUILD_TESTING)
  find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)
  add_test(NAME firmware-layout
    COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/verify_firmware.py"
      "${CMAKE_OBJDUMP}" "${CMAKE_NM}" "$<TARGET_FILE:firmware>"
      "${CMAKE_CURRENT_BINARY_DIR}/firmware.bin"
  )
endif()
