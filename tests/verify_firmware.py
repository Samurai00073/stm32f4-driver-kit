# SPDX-License-Identifier: MIT
"""Verify the linked STM32F446RE image without executing it."""

import re
import struct
import subprocess
import sys
from pathlib import Path


FLASH_BASE = 0x08000000
FLASH_END = FLASH_BASE + 512 * 1024
RAM_BASE = 0x20000000
RAM_END = RAM_BASE + 128 * 1024
VECTOR_COUNT = 16 + 97
STARTUP_COOKIE = 0x46344652
RESERVED_VECTORS = {7, 8, 9, 10, 13} | {
    16 + irq for irq in (61, 62, 79, 80, 82, 83, 85, 86, 88, 89, 90)
}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def run(*args):
    return subprocess.check_output(args, text=True)


def verify(objdump, nm, elf, binary):
    headers = run(objdump, "-f", elf)
    require("file format elf32-littlearm" in headers, "Expected a little-endian ARM ELF")
    entry_match = re.search(r"start address (0x[0-9a-f]+)", headers)
    require(entry_match is not None, "Missing ELF entry point")
    entry = int(entry_match[1], 16)
    sections = {}
    for line in run(objdump, "-h", elf).splitlines():
        match = re.match(r"\s*\d+\s+(\.\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)", line)
        if match:
            name, size, vma, lma = match.groups()
            sections[name] = tuple(int(value, 16) for value in (size, vma, lma))

    symbols = {}
    for line in run(nm, "--defined-only", "--format=posix", elf).splitlines():
        name, _, value, *_ = line.split()
        symbols[name] = int(value, 16)

    vector_size, vector_vma, vector_lma = sections[".isr_vector"]
    require(vector_vma == vector_lma == FLASH_BASE, "Vector table must start at flash base")
    require(vector_size == VECTOR_COUNT * 4, "Incorrect vector table size")
    require(symbols["vector_table"] == FLASH_BASE, "Incorrect vector_table symbol")

    image = Path(binary).read_bytes()
    require(vector_size < len(image) <= FLASH_END - FLASH_BASE, "Invalid flash image size")
    vectors = struct.unpack_from(f"<{VECTOR_COUNT}I", image)
    require(vectors[0] == symbols["__stack_top"] == RAM_END, "Incorrect reset stack pointer")
    require(vectors[1] == (symbols["Reset_Handler"] | 1) == entry, "Incorrect reset entry")

    text_size, text_vma, text_lma = sections[".text"]
    require(FLASH_BASE + vector_size <= text_vma == text_lma, "Code must follow vectors in flash")
    require(text_vma + text_size <= FLASH_BASE + len(image), "Code missing from flash image")
    for index, address in enumerate(vectors[1:], start=1):
        if index in RESERVED_VECTORS:
            require(address == 0, f"Reserved vector {index} must be zero")
        else:
            require(address & 1 and text_vma <= (address & ~1) < text_vma + text_size,
                    f"Vector {index} must point to Thumb code")

    data_size, data_vma, data_lma = sections[".data"]
    bss_size, bss_vma, _ = sections[".bss"]
    require(data_size > 0 and bss_size > 0, "Startup must exercise .data and .bss")
    require(text_vma + text_size <= data_lma, "Data initializers overlap code")
    require(data_lma + data_size == FLASH_BASE + len(image), "Image must end with data initializers")
    require(RAM_BASE <= data_vma < data_vma + data_size <= bss_vma, "Invalid data placement")
    require(bss_vma + bss_size <= symbols["__stack_limit"] == RAM_END - 2048,
            "Static RAM overlaps the reserved stack")
    require(symbols["__data_load"] == data_lma, "Startup data source mismatch")
    require((symbols["__data_start"], symbols["__data_end"]) == (data_vma, data_vma + data_size),
            "Startup data bounds mismatch")
    require((symbols["__bss_start"], symbols["__bss_end"]) == (bss_vma, bss_vma + bss_size),
            "Startup BSS bounds mismatch")
    cookie_offset = symbols["startup_data_cookie"] - data_vma
    require(0 <= cookie_offset <= data_size - 4, "Startup cookie must be in .data")
    cookie_file_offset = data_lma - FLASH_BASE + cookie_offset
    require(struct.unpack_from("<I", image, cookie_file_offset)[0] == STARTUP_COOKIE,
            "Startup cookie initializer is missing from the flash image")
    status = symbols["stm32f4_startup_status"]
    require(bss_vma <= status <= bss_vma + bss_size - 4, "Startup status must be in .bss")
    require(not run(nm, "--undefined-only", elf).strip(), "ELF contains unresolved symbols")
    print(f"Verified {VECTOR_COUNT} vectors, reset entry, startup probes and memory layout.")
    print(f"Flash image: {len(image)} / {FLASH_END - FLASH_BASE} bytes")
    print(f"Static SRAM: {bss_vma + bss_size - RAM_BASE} / {RAM_END - RAM_BASE} bytes")
    print(f"Stack reservation: {RAM_END - symbols['__stack_limit']} bytes")


if __name__ == "__main__":
    try:
        verify(*sys.argv[1:])
    except (KeyError, ValueError, OSError, subprocess.CalledProcessError) as error:
        sys.exit(f"Firmware verification failed: {error}")
