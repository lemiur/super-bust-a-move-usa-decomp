// se08rom.c -- what is where in \DATA\DATA03\DATA15.DAT, the sounds of set 8

#include "common.h"

static RomList romList_se08rom[] = {
    { 2048, 86896, 86896, NULL, 5 },
    { 88944, 1061, 7712, NULL, 4 }
};
RomFile RF_se08rom[] = { { "\\DATA\\DATA03\\DATA15.DAT;1", romList_se08rom, NULL, 90005, 2, 0xFFFFFFFF } };
