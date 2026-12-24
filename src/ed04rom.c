// ed04rom.c -- what is where in \DATA\DATA04\DATA13.DAT, the pictures of ending 4

#include "common.h"

static RomList romList_ed04rom[] = {
    { 32, 42843, 92288, NULL, 1 },
    { 42875, 537, 1216, NULL, 1 }
};
RomFile RF_ed04rom[] = { { "\\DATA\\DATA04\\DATA13.DAT;1", romList_ed04rom, NULL, 43412, 2, 0xFFFFFFFF } };
