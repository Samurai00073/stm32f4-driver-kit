include(FetchContent)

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
