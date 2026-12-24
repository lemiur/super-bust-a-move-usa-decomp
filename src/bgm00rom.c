// bgm00rom.c -- what is where in \DATA\DATA03\DATA01.DAT, the music of set 0

#include "common.h"

static RomList romList_bgm00rom[] = {
    { 2048, 120192, 120192, NULL, 5 },
    { 122240, 514, 3616, NULL, 4 },
    { 122880, 74, 74, NULL, 3 }
};
RomFile RF_bgm00rom[] = { { "\\DATA\\DATA03\\DATA01.DAT;1", romList_bgm00rom, NULL, 122954, 3, 0xFFFFFFFF } };
