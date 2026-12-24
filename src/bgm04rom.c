// bgm04rom.c -- what is where in \DATA\DATA03\DATA05.DAT, the music of set 4

#include "common.h"

static RomList romList_bgm04rom[] = {
    { 36, 207215, 212032, NULL, 5 },
    { 207251, 1482, 9760, NULL, 4 },
    { 208733, 10418, 29178, NULL, 3 }
};
RomFile RF_bgm04rom[] = { { "\\DATA\\DATA03\\DATA05.DAT;1", romList_bgm04rom, NULL, 219151, 3, 0xFFFFFFFF } };
