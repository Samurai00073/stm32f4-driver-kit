cmake_minimum_required(VERSION 3.24)
project(stm32f4_host_tests LANGUAGES C)

enable_testing()
add_executable(test_gpio_rcc
  test_gpio_rcc.c
  ../../src/stm32f4/gpio.c
  ../../src/stm32f4/rcc.c
)
target_include_directories(test_gpio_rcc PRIVATE . ../../include)
set_target_properties(test_gpio_rcc PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED YES
  C_EXTENSIONS NO
)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(test_gpio_rcc PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
add_test(NAME gpio-rcc-registers COMMAND test_gpio_rcc)
