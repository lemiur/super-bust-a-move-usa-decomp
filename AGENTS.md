# Source rules

The rules are those of the [Hard Hitter Tennis project](https://github.com/lemiur/hard-hitter-tennis-decomp/blob/main/AGENTS.md). The most important ones, and what is different here:

- **What counts:** every instruction and every address is the original's (`python tools/compare.py`), and `build/bin/rules` has no [match] finding. A function that differs doesn't stand in `src/`: its best version goes to
  `notes/open/NAME.c`, with what differs and what was tried. At the moment there is none.
- **Where the names come from:** this release has no debug info. `tools/borrow.c` gives it the Korean one, with the addresses of this release. Where the American code or data disagrees, the American bytes win:
  `config/borrow.csv`, `renumbered.csv` and `retyped.csv` have what was corrected, each with its reason. A local that only this release has gets a name of ours, with a comment that says so.
- **The compiler:** Sony's 2.9-991111-01 at `-O0`, for all files and without a workaround. Compile only through `tools/build.py`, `tools/compare.py` or `match`.
- **Names** are the recorded ones, odd spellings included. The functions of `task.s` were written in assembly: their names are symbols, their parameters' names are ours.
- **Constants** have recorded names, in `include/constants.h` and `include/romfiles.h`. Use one where the number has that meaning, never because the value is the same, and only in files whose debug info has it (`rules`, R5).
  A number without such a meaning stays a number. Hardware registers may have the names of Sony's manuals.
- **Generated files:** `include/types.h`, `constants.h`, `romfiles.h`, `functions.h`, `globals.h`, `const.h`, `title.h` and the lists in `config/`. Change `tools/extract.py` or the corrections above, not the files. `tools/setup.sh` writes them all.
- **`giftagAD` and `dispTitle`** are global in one file and static in others. `const.h` and `title.h` declare the globals; only the files that use them include these.
- **Drafts** (`build/bin/draft NAME`) are a start, not a finished function: read them against `show.py NAME`, and settle every `??` and every `structure:` note that shows another structure.
- **Files without functions:** 157 of the 209, most of them lists of where things stand on the disc (`*rom.c`). `compare.py` checks their contents (`DECLARE` lines).
- **Macros of our own** are in `include/library.h`, marked as ours, for expressions that repeat so exactly that there must have been one, and only where compiling confirms them. `SE_ON(n)` alone stands on 173 lines.
- **Packets:** `*(long *) &sp->prim = ...` and `((long *) &sp->gt0)[1] = ...` are Sony's way to write a register or a tag at once. They cast a member, not an offset, so R4 allows them.
- **Empty tests (R17).** This compiler keeps an empty `if`, an empty `else` and code that can't be reached, so the instructions prove them. `rules` accepts them where the function matches, and asks for a comment in the braces.
- **`do { ... } while (0)` (R17)** outside a macro stands in dispPlayer and checkBubbleToBubble only: the lines of the two jumps at its end show it.
- **Inline assembly (R18):** only where the original has instructions that C can't give, and only for the stretch that has them: the loops of ttWaitDMA (`bc0f`) and ttWaitVU1 (`bc2t`), and `SAVE_RA`, one `sw $ra`, in six functions:
  ttMalloc, ttMemalign, ttFree, ttAdd2OT, freeRomCtrl and freeRomCtrl0. getAlighmentMalc reads its return address with an `lw` and an `addi`, which the compiler never gives. `rules` checks these places.
- **Forms that only the bytes explain** are listed in NOTES.md, and have a `RULE-EXCEPTION` in `src/` where they break a rule.
- **Layout:** four spaces, the function's brace on its own line, other braces on the same line, always braced. The original's layout is unknown.
- **C dialect:** gnu89, declarations at the top of a block. `long` is 64 bits, pointers and `int` are 32. The game's texts are Shift-JIS; mcard.c alone is EUC-JP. `src/` is UTF-8, and the build converts it.
- **Tools:** new ones in C. `tools/` comes from the Hard Hitter, Go Go Golf and MTV Music Generator 2 projects, so parts of it speak of those games.
