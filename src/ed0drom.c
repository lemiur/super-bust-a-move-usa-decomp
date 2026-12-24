// ed0drom.c -- what is where in \DATA\DATA04\DATA1C.DAT, the pictures of ending d

#include "common.h"

static RomList romList_ed0drom[] = {
    { 32, 111966, 130880, NULL, 1 },
    { 111998, 537, 1216, NULL, 1 }
};
RomFile RF_ed0drom[] = { { "\\DATA\\DATA04\\DATA1C.DAT;1", romList_ed0drom, NULL, 112535, 2, 0xFFFFFFFF } };
