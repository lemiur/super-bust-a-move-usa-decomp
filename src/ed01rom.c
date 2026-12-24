// ed01rom.c -- what is where in \DATA\DATA04\DATA10.DAT, the pictures of ending 1

#include "common.h"

static RomList romList_ed01rom[] = {
    { 32, 23982, 92288, NULL, 1 },
    { 24014, 537, 1216, NULL, 1 }
};
RomFile RF_ed01rom[] = { { "\\DATA\\DATA04\\DATA10.DAT;1", romList_ed01rom, NULL, 24551, 2, 0xFFFFFFFF } };
