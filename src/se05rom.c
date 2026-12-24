// se05rom.c -- what is where in \DATA\DATA03\DATA12.DAT, the sounds of set 5

#include "common.h"

static RomList romList_se05rom[] = {
    { 2048, 72000, 72000, NULL, 5 },
    { 74048, 1128, 8224, NULL, 4 }
};
RomFile RF_se05rom[] = { { "\\DATA\\DATA03\\DATA12.DAT;1", romList_se05rom, NULL, 75176, 2, 0xFFFFFFFF } };
