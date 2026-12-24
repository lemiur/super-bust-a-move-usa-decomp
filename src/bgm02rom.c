// bgm02rom.c -- what is where in \DATA\DATA03\DATA03.DAT, the music of set 2

#include "common.h"

static RomList romList_bgm02rom[] = {
    { 36, 117263, 124336, NULL, 5 },
    { 117299, 1239, 8224, NULL, 4 },
    { 118538, 2074, 4273, NULL, 3 }
};
RomFile RF_bgm02rom[] = { { "\\DATA\\DATA03\\DATA03.DAT;1", romList_bgm02rom, NULL, 120612, 3, 0xFFFFFFFF } };
