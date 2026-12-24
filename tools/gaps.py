#!/usr/bin/env python3
"""gaps.py -- find data that no variable covers, in the game's own part of the executable

A borrowed debug record brings the size that a variable has in the other release. Where this release has more, the rest
stands behind the variable, and nothing compares it. This prints every such place that isn't zero.

Texts and jump tables stand between the variables of .rodata as well. compare.py compares those as a file's constants, so
a place in .rodata is only printed for a file that has no function (nothing says there where its constants begin).
"""
import bisect
import csv
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import stabs
from build import ROOT

with open(os.path.join(ROOT, "config", "game.json"), encoding="utf-8") as f:
    elf = stabs.Elf(os.path.join(ROOT, "orig", json.load(f)["exe"]))
rows = []
for r in csv.DictReader(open(os.path.join(ROOT, "config", "symbols.csv"), encoding="utf-8")):
    rows.append((int(r["address"], 16), int(r["size"]), r["name"], ""))
own = []
for r in csv.DictReader(open(os.path.join(ROOT, "config", "variables.csv"), encoding="utf-8")):
    own.append((int(r["address"], 16), int(r["size"]), r["name"], r["file"]))
starts = sorted({a for a, _s, _n, _f in rows + own})
found = 0
with open(os.path.join(ROOT, "config", "functions.csv"), encoding="utf-8") as f:
    code = {r["file"] for r in csv.DictReader(f)}
for a, size, name, file in sorted(own):
    i = bisect.bisect_right(starts, a)
    if i == len(starts):
        continue
    end, after = a + size, starts[i]
    if after <= end or after - end > 0x4000:
        continue
    section, o = next(((n, s[4] + end - s[3]) for n, s in elf.list if s[3] and s[1] != 8 and s[3] <= end < s[3] + s[5]), ("", None))
    if o is None:
        continue
    b = elf.data[o:o + after - end]
    if b.strip(b"\0") and not (section == ".rodata" and file in code):
        found += 1
        print(f"0x{end:08X} {section} {len(b):6d} bytes behind {name} ({file}, {size} bytes): {b[:24].hex(' ', 4)}")
print(f"{found} places")
