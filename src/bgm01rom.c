// bgm01rom.c -- what is where in \DATA\DATA03\DATA02.DAT, the music of set 1

#include "common.h"

static RomList romList_bgm01rom[] = {
    { 2048, 70880, 70880, NULL, 5 },
    { 72928, 513, 3616, NULL, 4 },
    { 73728, 66, 66, NULL, 3 }
};
RomFile RF_bgm01rom[] = { { "\\DATA\\DATA03\\DATA02.DAT;1", romList_bgm01rom, NULL, 73794, 3, 0xFFFFFFFF } };
