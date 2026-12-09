cmake_minimum_required(VERSION 3.24)
project(stm32f4_driver_kit LANGUAGES C ASM)

include(FetchContent)
include(CTest)
FetchContent_Declare(cmsis_core
  URL https://codeload.github.com/ARM-software/CMSIS_5/tar.gz/2b7495b8535bdcb306dac29b9ded4cfb679d7e5c
  URL_HASH SHA256=9f7f0080795b1635b82d9f7b084d37011866cd78365749997391ba0f9602f9fe
  SOURCE_SUBDIR CMSIS/Core/Include
)
FetchContent_Declare(cmsis_device
  URL https://codeload.github.com/STMicroelectronics/cmsis_device_f4/tar.gz/5f41fb29d22773896c780052bf61e47fc924d524
  URL_HASH SHA256=7b70f5e3613eac5472426b206765620aa4192d96df1f21a3a5d84ea999f70c41
  SOURCE_SUBDIR Include
)
FetchContent_MakeAvailable(cmsis_core cmsis_device)

set(architecture -mcpu=cortex-m4 -mthumb -mfloat-abi=soft)
set(linker_script "${CMAKE_CURRENT_SOURCE_DIR}/firmware/stm32f446re.ld")

add_executable(firmware firmware/startup.S firmware/main.c)
set_target_properties(firmware PROPERTIES
  SUFFIX ".elf"
  C_STANDARD 11
  C_STANDARD_REQUIRED YES
  C_EXTENSIONS NO
  LINK_DEPENDS "${linker_script}"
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
      "${CMAKE_CURRENT_SOURCE_DIR}/scripts/verify_firmware.py"
      "${CMAKE_OBJDUMP}" "${CMAKE_NM}" "$<TARGET_FILE:firmware>"
      "${CMAKE_CURRENT_BINARY_DIR}/firmware.bin"
  )
endif()
