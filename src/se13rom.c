// se13rom.c -- what is where in \DATA\DATA03\DATA1A.DAT, the sounds of set 13

#include "common.h"

static RomList romList_se13rom[] = {
    { 32, 76025, 76256, NULL, 5 },
    { 76057, 786, 5664, NULL, 4 }
};
RomFile RF_se13rom[] = { { "\\DATA\\DATA03\\DATA1A.DAT;1", romList_se13rom, NULL, 76843, 2, 0xFFFFFFFF } };
