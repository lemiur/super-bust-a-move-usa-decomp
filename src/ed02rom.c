// ed02rom.c -- what is where in \DATA\DATA04\DATA11.DAT, the pictures of ending 2

#include "common.h"

static RomList romList_ed02rom[] = {
    { 32, 37605, 92288, NULL, 1 },
    { 37637, 537, 1216, NULL, 1 }
};
RomFile RF_ed02rom[] = { { "\\DATA\\DATA04\\DATA11.DAT;1", romList_ed02rom, NULL, 38174, 2, 0xFFFFFFFF } };
