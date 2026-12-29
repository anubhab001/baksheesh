#!/bin/bash
# Host check, then build for Cortex-M4 and run in the emulator (Linux).
# Needs gcc, python3 with unicorn, and arm-none-eabi-gcc (set TC to its bin directory
# if it is not on the PATH).
set -e
cd "$(dirname "$0")"
TC=${TC:+$TC/}
TESTS=../reference/testcases.md
python3 gen_ks.py
gcc -O2 -Wall -o test_host test_host.c baksheesh.c
./test_host $TESTS
CFLAGS="-O3 -mcpu=cortex-m4 -mthumb -ffreestanding -fno-builtin -nostdlib -nostartfiles"
${TC}arm-none-eabi-gcc $CFLAGS -T link.ld -Wl,-e,0 -o bench.elf baksheesh.c baksheesh_fast.s
${TC}arm-none-eabi-objcopy -O binary -j .text bench.elf bench.bin
${TC}arm-none-eabi-nm bench.elf > bench.sym
python3 emu.py bench.bin bench.sym $TESTS
