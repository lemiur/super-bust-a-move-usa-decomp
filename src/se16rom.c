// se16rom.c -- what is where in \DATA\DATA03\DATA1D.DAT, the sounds of set 16

#include "common.h"

static RomList romList_se16rom[] = {
    { 2048, 59632, 59632, NULL, 5 },
    { 61680, 718, 5152, NULL, 4 }
};
RomFile RF_se16rom[] = { { "\\DATA\\DATA03\\DATA1D.DAT;1", romList_se16rom, NULL, 62398, 2, 0xFFFFFFFF } };
