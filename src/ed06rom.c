// ed06rom.c -- what is where in \DATA\DATA04\DATA15.DAT, the pictures of ending 6

#include "common.h"

static RomList romList_ed06rom[] = {
    { 32, 46148, 92288, NULL, 1 },
    { 46180, 537, 1216, NULL, 1 }
};
RomFile RF_ed06rom[] = { { "\\DATA\\DATA04\\DATA15.DAT;1", romList_ed06rom, NULL, 46717, 2, 0xFFFFFFFF } };
