// bgm13rom.c -- what is where in \DATA\DATA04\DATA08.DAT, the music of set 13

#include "common.h"

static RomList romList_bgm13rom[] = {
    { 36, 278766, 281424, NULL, 5 },
    { 278802, 1290, 8224, NULL, 4 },
    { 280092, 4790, 6893, NULL, 3 }
};
RomFile RF_bgm13rom[] = { { "\\DATA\\DATA04\\DATA08.DAT;1", romList_bgm13rom, NULL, 284882, 3, 0xFFFFFFFF } };
