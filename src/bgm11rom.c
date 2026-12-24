// bgm11rom.c -- what is where in \DATA\DATA03\DATA0B.DAT, the music of set 11

#include "common.h"

static RomList romList_bgm11rom[] = {
    { 2048, 497520, 497520, NULL, 5 },
    { 499568, 2119, 14368, NULL, 4 },
    { 501687, 11439, 23699, NULL, 3 }
};
RomFile RF_bgm11rom[] = { { "\\DATA\\DATA03\\DATA0B.DAT;1", romList_bgm11rom, NULL, 513126, 3, 0xFFFFFFFF } };
