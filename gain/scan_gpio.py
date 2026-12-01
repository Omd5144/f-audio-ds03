#!/usr/bin/env python3
"""Scan DS03_FIRMWARE.BIN for movw/movt pairs building GPIO DR_SET/CLEAR
addresses, then disassemble around each hit to show the mask written."""
import struct, sys
sys.path.insert(0, '/home/hatch/workspace/f-audio-pkf/analysis/venv/lib/python3.12/site-packages')
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

BIN = '/home/hatch/workspace/kh-fw/DS03_FIRMWARE.BIN'
data = open(BIN, 'rb').read()

def pats(imm16, base_hw1):
    i = (imm16 >> 11) & 1; imm4 = (imm16 >> 12) & 0xF
    imm3 = (imm16 >> 8) & 7; imm8 = imm16 & 0xFF
    hw1 = base_hw1 | (i << 10) | imm4
    out = {}
    for rd in range(16):
        hw2 = (imm3 << 12) | (rd << 8) | imm8
        out[rd] = struct.pack('<HH', hw1, hw2)
    return out

def scan(va):
    lo, hi = va & 0xFFFF, (va >> 16) & 0xFFFF
    movw_p = pats(lo, 0xF240); movt_p = pats(hi, 0xF2C0)
    hits = []
    for rd, pat in movw_p.items():
        start = 0
        while True:
            o = data.find(pat, start)
            if o < 0: break
            for k in range(2, 18, 2):
                if data[o+k:o+k+4] == movt_p[rd]:
                    hits.append((o, rd))
                    break
            start = o + 2
    return hits

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.detail = False

targets = {
    0x401B8084: 'GPIO1_DR_SET',
    0x401B8088: 'GPIO1_DR_CLEAR',
    0x401BC084: 'GPIO2_DR_SET',
    0x401BC088: 'GPIO2_DR_CLEAR',
}
for va, name in targets.items():
    hits = scan(va)
    print(f'== {name} {va:#x}: {len(hits)} sites ==')
    for off, rd in sorted(hits):
        print(f'--- file off {off:#x} (r{rd}) ---')
        lo = max(0, off - 8)
        hi = min(len(data), off + 44)
        for ins in md.disasm(data[lo:hi], lo):
            print(f'    {ins.address:#x}: {ins.mnemonic}\t{ins.op_str}')
