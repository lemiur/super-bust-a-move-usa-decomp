// se03rom.c -- what is where in \DATA\DATA03\DATA0F.DAT, the sounds of set 3

#include "common.h"

static RomList romList_se03rom[] = {
    { 2048, 92992, 92992, NULL, 5 },
    { 95040, 1329, 9760, NULL, 4 }
};
RomFile RF_se03rom[] = { { "\\DATA\\DATA03\\DATA0F.DAT;1", romList_se03rom, NULL, 96369, 2, 0xFFFFFFFF } };
