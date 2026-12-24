# Notes

What is said here is about this release. NOTES.md of the Korean one, [Super Puzzle Bobble](https://github.com/lemiur/super-puzzle-bobble-korea-decomp), has the rest: the compiler's tests, the forms that only the bytes explain, the mistakes of the original.

## How it was done, 2026-12-24

| Step | Functions that match, of 945 | Bytes, of 831,652 |
|---|---|---|
| The finished Korean source, untouched | 880 | 787,720, 94.7% |
| The American tables and small changes put in, the messages of mcard.c and the code of malc.c restored | **945** | 831,652, 100% |

- The first number was 801 until tools/borrow.c told the system calls apart: their stubs differ only in the number they load.
- 50 of the 209 files differ from the Korean source.

## The borrowed debug info

- The code of both programs is cut into functions. 1,414 have the same instructions, addresses aside, and 113 changed ones lie between two of these in the same order. All 945 of the game's own have a partner. 179 don't: they are in Sony's
  libraries, which are older here.
- Variables: 690 are placed by an instruction that uses them, 1,226 by a pointer in a table, 237 between two neighbours that moved by the same distance, 135 by their contents, 1 by a pointer in a table that changed, 2 by hand.
- **What the comparison proves:** an address gets its name from all places that use it, and the comparison then checks each single use, the contents and the size. So one wrong use is noticed. A variable that only one instruction
  uses could take the wrong name unnoticed, but there is none without contents or a neighbour that confirm it. (`borrow` counts them.)
- Seven addresses had two candidates. Six are in the libraries. The seventh is ttStartTask: 390 uses against 1.
- What it can't prove: that a name still has the meaning it has in the Korean release, where the code around it differs.

## What differs from the Korean release

The American one is the older of the two: its title says 2000 in place of 2002, and its libraries are older.

- **mcard.c, 46 functions:** the messages of the programmers are still here, in Japanese and in EUC-JP, while all other files are Shift-JIS. They also explain the empty tests of the Korean source: a print stood under each. Many say
  "error sceMcUnformat" where another function failed, and some functions give the name of another to chkPortSlot: both are the original's.
- **chkPortSlot** has a third parameter, the name of the function that asks. The Korean release has two parameters. `func` is our name for it.
- **malc.c:** setMemoryLeakChkArea fills the last 256 bytes of each block with '#', and chkMemoryLeak prints which block was written past its end. In the Korean release both are empty. initMalc checks its arguments, freeMalc looks the
  block up in the list, and getAlighmentMalc notes who called it. It reads its return
  address with two instructions of assembly: the compiler never gives the `addi`, and `__builtin_return_address(0)` gives other code.
- **motherTask** shows two more screens at the start, dispLegal and dispAccLogo. The Korean source has both functions, but doesn't call them.
- **The staff roll** (ending.c) has 119 lines in place of 65: Acclaim's staff. Their texts are in the Korean program too, unused. dispEnding scrolls further.
- **The memory card:** "BASLUS-20115SPB" and "Super Bust-A-Move"; 29 messages in place of 33. saveTask compares the free space with plain numbers (70276, 54724), where the Korean release takes them from MCardChkSize.
- **ttReadPad** also clears phase and rterm_id when another kind of pad was plugged in.
- **sndcom.c:** the bank `taitos` stands before `base16`, not at the end (`config/renumbered.csv`).
- **sceCdlFILE** is 32 bytes, without `flag` (`config/retyped.csv`), and the program loads IOPRP202.IMG, not IOPRP250.IMG: older libraries.
- **bgm05rom.c** has a fourth file, 74 bytes like the third. Its name isn't known: the Korean release has three.
- 39 of the lists of files on the disc (`*rom.c`, sndcom.c) and the map of the disc (cdsearch.c) have other numbers, BECtbl (bubble.c) another order.

## Carried over

- The exceptions of the Korean source (SAVE_RA in six functions, `do { } while (0)` in two, the assembly of ttWaitDMA and ttWaitVU1, our macros, the forms that only the bytes explain) are used here for the same functions, whose
  instructions are the same.

## Sizes

A borrowed debug record brings the Korean size of a table. Where this release has more, the rest stands behind the variable, and `compare.py` doesn't see it. `python tools/gaps.py` prints what stands there: 16 places, all of them
short texts (321), and each of them is in the compiled files, too. It found the fourth file of bgm05rom.c, which the first version of this source left out. The counts in all 154 `RF_` tables agree with their lists.

## Not checked

- Nothing was run. A description that says what is on the screen comes from reading the code.
- The `structure:` notes of `match` compare with Korean lines. They weren't looked at again.
- In mcard.c the prints are placed where the instructions have them; blank lines and braces around them are ours.
- setMemoryLeakChkArea, chkMemoryLeak: the names of the locals are ours, and marked.
- The European Super Bust-A-Move wasn't looked at. It may be the same case: 95% of its code has a namesake in the Korean release.
