// se17rom.c -- what is where in \DATA\DATA04\DATA00.DAT, the sounds of set 17

#include "common.h"

static RomList romList_se17rom[] = {
    { 2048, 26016, 26016, NULL, 5 },
    { 28064, 650, 4640, NULL, 4 }
};
RomFile RF_se17rom[] = { { "\\DATA\\DATA04\\DATA00.DAT;1", romList_se17rom, NULL, 28714, 2, 0xFFFFFFFF } };
