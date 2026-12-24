// bgm12rom.c -- what is where in \DATA\DATA04\DATA07.DAT, the music of set 12

#include "common.h"

static RomList romList_bgm12rom[] = {
    { 2048, 473600, 473600, NULL, 5 },
    { 475648, 1804, 11808, NULL, 4 },
    { 477452, 6390, 6819, NULL, 3 }
};
RomFile RF_bgm12rom[] = { { "\\DATA\\DATA04\\DATA07.DAT;1", romList_bgm12rom, NULL, 483842, 3, 0xFFFFFFFF } };
