// ed05rom.c -- what is where in \DATA\DATA04\DATA14.DAT, the pictures of ending 5

#include "common.h"

static RomList romList_ed05rom[] = {
    { 32, 18192, 92288, NULL, 1 },
    { 18224, 537, 1216, NULL, 1 }
};
RomFile RF_ed05rom[] = { { "\\DATA\\DATA04\\DATA14.DAT;1", romList_ed05rom, NULL, 18761, 2, 0xFFFFFFFF } };
