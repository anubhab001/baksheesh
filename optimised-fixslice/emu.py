#!/usr/bin/env python3
"""Runs the Cortex-M4 binary under Unicorn, checks the outputs on the test cases and counts
the executed instructions (not cycles).
Usage: python3 emu.py bench.bin bench.sym ../reference/testcases.md"""
import sys
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE
from unicorn.arm_const import (UC_CPU_ARM_CORTEX_M4, UC_ARM_REG_R0, UC_ARM_REG_R1,
                               UC_ARM_REG_R2, UC_ARM_REG_SP, UC_ARM_REG_LR)

FLASH, RAM = 0x08000000, 0x20000000
STOP = FLASH + 0x100000 - 0x100        # return address (never executed)
KEY, PT, CT, RK = RAM + 0x1000, RAM + 0x1100, RAM + 0x1200, RAM + 0x2000

code = open(sys.argv[1], "rb").read()
sym = {}
for line in open(sys.argv[2]):
    p = line.split()
    if len(p) == 3:
        sym[p[2]] = int(p[0], 16)
rows = [[c.strip() for c in l.split("|")[2:5]] for l in open(sys.argv[3]) if l.startswith("|")]
cases = [[bytes.fromhex(v) for v in r] for r in rows if len(r) == 3 and all(len(v) == 32 for v in r)]

uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.ctl_set_cpu_model(UC_CPU_ARM_CORTEX_M4)
uc.mem_map(FLASH, 0x100000)
uc.mem_map(RAM, 0x20000)
uc.mem_write(FLASH, code)
count = [0]
uc.hook_add(UC_HOOK_CODE, lambda u, a, s, d: count.__setitem__(0, count[0] + 1),
            begin=FLASH, end=FLASH + len(code))


def call(name, *args):
    for reg, v in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2), args):
        uc.reg_write(reg, v)
    uc.reg_write(UC_ARM_REG_SP, RAM + 0x20000 - 16)
    uc.reg_write(UC_ARM_REG_LR, STOP | 1)
    count[0] = 0
    uc.emu_start(sym[name] | 1, STOP)
    return count[0]


bad = 0
print(f"{'code':5} {'key schedule':>12} {'encryption':>10}  test cases")
for var, encf in (("C", "baksheesh_c_encrypt_block"), ("asm", "baksheesh_encrypt_block")):
    ok, ks_n, enc_n = 0, set(), set()
    for k, p, c in cases:
        uc.mem_write(KEY, k)
        uc.mem_write(PT, p)
        uc.mem_write(RK, bytes(1024))
        ks_n.add(call("baksheesh_keyschedule", RK, KEY))
        enc_n.add(call(encf, CT, RK, PT))
        ok += bytes(uc.mem_read(CT, 16)) == c
    f = lambda s: str(min(s)) if len(s) == 1 else f"{min(s)}-{max(s)}"
    print(f"{var:5} {f(ks_n):>12} {f(enc_n):>10}  {ok}/{len(cases)} pass")
    bad += ok != len(cases)
sys.exit(bad != 0)
