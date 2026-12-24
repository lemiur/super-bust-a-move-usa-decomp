// se18rom.c -- what is where in \DATA\DATA04\DATA01.DAT, the sounds of set 18

#include "common.h"

static RomList romList_se18rom[] = {
    { 2048, 52288, 52288, NULL, 5 },
    { 54336, 716, 5152, NULL, 4 }
};
RomFile RF_se18rom[] = { { "\\DATA\\DATA04\\DATA01.DAT;1", romList_se18rom, NULL, 55052, 2, 0xFFFFFFFF } };
