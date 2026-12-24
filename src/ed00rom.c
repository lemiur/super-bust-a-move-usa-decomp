// ed00rom.c -- what is where in \DATA\DATA04\DATA0F.DAT, the pictures of ending 0

#include "common.h"

static RomList romList_ed00rom[] = {
    { 32, 27850, 92288, NULL, 1 },
    { 27882, 537, 1216, NULL, 1 }
};
RomFile RF_ed00rom[] = { { "\\DATA\\DATA04\\DATA0F.DAT;1", romList_ed00rom, NULL, 28419, 2, 0xFFFFFFFF } };
