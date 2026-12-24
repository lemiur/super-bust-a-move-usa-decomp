# Super Bust-A-Move decompilation (USA)

A byte-matching decompilation of **Super Bust-A-Move (USA)**, PlayStation 2, SLUS-20115. The game has no debug info. Its names, types and source files are those of the Korean release, [Super Puzzle Bobble](https://github.com/lemiur/super-puzzle-bobble-korea-decomp), which was built from the same source a little later and has all of it.

**Progress: all 945 functions** of the game's own code compile to the original's bytes, 831,652 of 831,652. `src/` has all 209 files: 52 with functions and 157 with data only.

NOTES.md says what differs from the Korean release, how the names were carried over, and what is not certain.

No executable, picture, sound or other file of the game is in this repository, and neither is a compiler. You need your own copies of both games. The levels and texts that stand in the code are here, because the
source doesn't match without them. They belong to their owners. This is an unofficial project, not connected with the game's developer or publishers.

## Setup

1. Put two files in `orig/`: the disc's `SLUS_201.15`, SHA-1 `eafdef0236d521c1e763f764aa8deea1fe8699b3`, and `SLKA_150.43` of the Korean *Super Puzzle Bobble Collection*, Disc 1, SHA-1 `b3a499744ef18fef7f65086d1c8e29c9f0a35ac8`.
2. Get `ee-gcc2.9-991111-01` from [decompme/compilers](https://github.com/decompme/compilers), in a folder of its name under `~/ps2-compilers`. For another place, change "compilers" in
   `config/toolchain.json` or set `HH_COMPILERS`. It is a Linux program. The scripts are written for Windows and run it in WSL; plain Linux isn't tested.
3. `bash tools/setup.sh` from Git Bash (about 10 seconds). It builds the C tools, makes `orig/SLUS_201.15.debug`, and generates the headers and lists. All 2,839 layout checks must pass.

You need Python 3.9 or later. `pip install capstone` adds instruction text to the listings.

## The borrowed debug info

`build/bin/borrow` writes `orig/SLUS_201.15.debug`: the American executable, unchanged, with the Korean symbol table and debug records behind it, in which every address is the one of this release. All other tools read
that file. NOTES.md says how the addresses are found and how far they can be trusted. So a name, a type or a line that a tool shows is Korean evidence; the instructions and contents are American.

- `config/borrow.csv`: addresses and sizes found by hand.
- `config/renumbered.csv`: names whose number is another one here.
- `config/retyped.csv`: structures that have a member less here.

## Working on a function

```
python tools/show.py initSlavePad                       # prototype, locals, original source lines and instructions with names
python tools/show.py pad.c                              # a file's variables and functions, in order
python tools/compare.py --todo 20                       # the smallest functions still to do
python tools/compare.py                                 # the gate: build what changed and compare everything
```

The C tools run in WSL. From PowerShell, put `wsl.exe -e` in front:

```
build/bin/draft initSlavePad                            # a first draft in C; also FILE.c, or all -o DIR
build/bin/match initSlavePad                            # compile, compare, and show what differs by statement (-a: every instruction)
build/bin/match pad.c                                   # one line for each function in the file
build/bin/near initSlavePad                             # near-twins in this game
build/bin/rules                                         # check src/ against the source rules (exit code 1: a [match] rule is broken)
```

- Below a MATCH, `structure:` means that the bytes are right but the original was written in another form. Settle those that show another structure, such as an `else` or a value in a declaration, before a function is finished. Missing braces and line breaks are layout. The lines are the Korean ones: in the functions that differ they prove nothing.
- `DECLARE` lines are about variables: size, contents, static or not. They are the only check of the 157 files without functions.
- `CONSTANTS` lines, only from `compare.py`, are about the constants of a file as a whole.
- In a draft, `??` marks something it doesn't express.
- To use another source folder: `match -s DIR`; `HH_SRC` for `near` and `rules`; `HH_SRC` and `HH_BUILD` for `compare.py`.

A function counts as matched when its length and every instruction are identical, every address points at the same function, variable or constant as in the original, and it declares
the same static variables. It must also pass the [match] rules (`rules`); until then it is MATCH-PENDING.

## Compiler

| | |
|---|---|
| Compiler, assembler | Sony `ee-gcc 2.9-991111-01`, C, without any workaround |
| Flags | `-O0 -g -G8 -fno-common`; assembler `-g -G8` |

The same as for the Korean release, whose NOTES.md has the test of the other releases.

## Layout

| Path | |
|---|---|
| `src/` | the decompiled C, in one folder like the original's `k` |
| `include/types.h`, `constants.h`, `romfiles.h`, `functions.h`, `globals.h`, `const.h`, `title.h` | generated from the debug info; don't edit |
| `include/library.h` | the library functions that the game calls, and our macros. Written by hand |
| `config/` | the compiler settings, what differs from the borrowed debug info, and generated lists of functions, variables and symbols |
| `tools/` | extraction, build, comparison, drafts and the rule checker. `tools/game.h` and the top of `tools/stabs.py` have what is particular to this game |
| `docs/idioms.md` | which C gives which instructions |
| `notes/recorded-enums.txt` | the recorded names of the game's numbers, with the files that have them |
| `NOTES.md`, `AGENTS.md` | what is known and open; the source rules |

## Is the comparison to be trusted?

`build/bin/mutate` plants a mistake in the matching functions and compares again. A round with 944 of the functions (2026-12-24) planted 727 mistakes that compile, and 2 of them still matched: `while (2)` for `while (1)`, twice, which
is the same code. How far the borrowed names can be trusted is another question: see NOTES.md.

The self-tests of the tools are in [Hard Hitter Tennis](https://github.com/lemiur/hard-hitter-tennis-decomp), where the tools come from.

## Not done yet

- The game was never run for this project. What the comments say about it comes from reading the code.
- There is no link step: functions are compared one by one, and no complete executable is built.
- The names are Korean evidence. Where the American code differs, a name could mean something else.
