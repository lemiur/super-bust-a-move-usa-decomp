// se00rom.c -- what is where in \DATA\DATA03\DATA0C.DAT, the sounds of set 0

#include "common.h"

static RomList romList_se00rom[] = {
    { 2048, 98464, 98464, NULL, 5 },
    { 100512, 1127, 8224, NULL, 4 }
};
RomFile RF_se00rom[] = { { "\\DATA\\DATA03\\DATA0C.DAT;1", romList_se00rom, NULL, 101639, 2, 0xFFFFFFFF } };
