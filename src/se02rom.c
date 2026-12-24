// se02rom.c -- what is where in \DATA\DATA03\DATA0E.DAT, the sounds of set 2

#include "common.h"

static RomList romList_se02rom[] = {
    { 2048, 76080, 76080, NULL, 5 },
    { 78128, 1127, 8224, NULL, 4 }
};
RomFile RF_se02rom[] = { { "\\DATA\\DATA03\\DATA0E.DAT;1", romList_se02rom, NULL, 79255, 2, 0xFFFFFFFF } };
