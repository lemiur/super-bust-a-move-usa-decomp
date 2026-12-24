// bgm10rom.c -- what is where in \DATA\DATA03\DATA0A.DAT, the music of set 10

#include "common.h"

static RomList romList_bgm10rom[] = {
    { 2048, 400352, 400352, NULL, 5 },
    { 402400, 1732, 10784, NULL, 4 },
    { 404132, 9717, 15151, NULL, 3 }
};
RomFile RF_bgm10rom[] = { { "\\DATA\\DATA03\\DATA0A.DAT;1", romList_bgm10rom, NULL, 413849, 3, 0xFFFFFFFF } };
