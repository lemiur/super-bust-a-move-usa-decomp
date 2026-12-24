// ed08rom.c -- what is where in \DATA\DATA04\DATA17.DAT, the pictures of ending 8

#include "common.h"

static RomList romList_ed08rom[] = {
    { 32, 20416, 92288, NULL, 1 },
    { 20448, 537, 1216, NULL, 1 }
};
RomFile RF_ed08rom[] = { { "\\DATA\\DATA04\\DATA17.DAT;1", romList_ed08rom, NULL, 20985, 2, 0xFFFFFFFF } };
