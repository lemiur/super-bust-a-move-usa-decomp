// ed09rom.c -- what is where in \DATA\DATA04\DATA18.DAT, the pictures of ending 9

#include "common.h"

static RomList romList_ed09rom[] = {
    { 32, 39642, 92288, NULL, 1 },
    { 39674, 537, 1216, NULL, 1 }
};
RomFile RF_ed09rom[] = { { "\\DATA\\DATA04\\DATA18.DAT;1", romList_ed09rom, NULL, 40211, 2, 0xFFFFFFFF } };
