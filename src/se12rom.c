// se12rom.c -- what is where in \DATA\DATA03\DATA19.DAT, the sounds of set 12

#include "common.h"

static RomList romList_se12rom[] = {
    { 2048, 43136, 43136, NULL, 5 },
    { 45184, 717, 5152, NULL, 4 }
};
RomFile RF_se12rom[] = { { "\\DATA\\DATA03\\DATA19.DAT;1", romList_se12rom, NULL, 45901, 2, 0xFFFFFFFF } };
