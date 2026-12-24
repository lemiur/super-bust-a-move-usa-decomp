// ed03rom.c -- what is where in \DATA\DATA04\DATA12.DAT, the pictures of ending 3

#include "common.h"

static RomList romList_ed03rom[] = {
    { 32, 26743, 92288, NULL, 1 },
    { 26775, 537, 1216, NULL, 1 }
};
RomFile RF_ed03rom[] = { { "\\DATA\\DATA04\\DATA12.DAT;1", romList_ed03rom, NULL, 27312, 2, 0xFFFFFFFF } };
