# Third-party components

Archives are pinned by commit and SHA-256 in [cmsis.cmake](cmsis.cmake).
CMake fetches only the dependencies required by the build and uses their
headers. The source archives carry the upstream license texts.

| Component | Release | Commit |
| --- | --- | --- |
| Arm CMSIS 5 | 5.9.0 | `2b7495b8535bdcb306dac29b9ded4cfb679d7e5c` |
| ST CMSIS Device F4 | 2.6.10 | `5f41fb29d22773896c780052bf61e47fc924d524` |

The interrupt ordering in
[interrupt_vectors.inc](../platform/stm32f446re/interrupt_vectors.inc) was
adapted from the ST GCC startup template at the pinned device revision.
That file retains its ST notice and [Apache-2.0 license](Apache-2.0.txt).

- [Arm upstream CMSIS](https://github.com/ARM-software/CMSIS_5)
- [ST upstream CMSIS Device F4](https://github.com/STMicroelectronics/cmsis_device_f4)
