#!/bin/bash
# setup.sh -- everything that has to be generated: the C tools, the executable with borrowed debug info, headers and lists. Run it from Git Bash.
cd "$(dirname "$0")/.." || exit 1
export MSYS_NO_PATHCONV=1
mkdir -p build
WSL=; [ -n "$WINDIR" ] && WSL="wsl.exe -e"
$WSL make -s -j 8 -C tools 2> build/make.txt || { cat build/make.txt; exit 1; }
$WSL build/bin/borrow orig/SLKA_150.43 orig/SLUS_201.15 orig/SLUS_201.15.debug -v > build/borrow.txt || { tail -4 build/borrow.txt; exit 1; }
tail -3 build/borrow.txt
python tools/extract.py | tail -1 && python tools/build.py --types | tail -1
