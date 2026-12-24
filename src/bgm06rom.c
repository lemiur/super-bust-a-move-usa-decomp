// bgm06rom.c -- what is where in \DATA\DATA03\DATA07.DAT, the music of set 6

#include "common.h"

static RomList romList_bgm06rom[] = {
    { 36, 205198, 220016, NULL, 5 },
    { 205234, 1375, 8736, NULL, 4 },
    { 206609, 3864, 8037, NULL, 3 }
};
RomFile RF_bgm06rom[] = { { "\\DATA\\DATA03\\DATA07.DAT;1", romList_bgm06rom, NULL, 210473, 3, 0xFFFFFFFF } };
