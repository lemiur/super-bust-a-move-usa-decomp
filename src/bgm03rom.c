// bgm03rom.c -- what is where in \DATA\DATA03\DATA04.DAT, the music of set 3

#include "common.h"

static RomList romList_bgm03rom[] = {
    { 36, 427005, 438176, NULL, 5 },
    { 427041, 1616, 10272, NULL, 4 },
    { 428657, 14369, 46388, NULL, 3 }
};
RomFile RF_bgm03rom[] = { { "\\DATA\\DATA03\\DATA04.DAT;1", romList_bgm03rom, NULL, 443026, 3, 0xFFFFFFFF } };
