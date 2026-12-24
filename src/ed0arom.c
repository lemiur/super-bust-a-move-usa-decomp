// ed0arom.c -- what is where in \DATA\DATA04\DATA19.DAT, the pictures of ending a

#include "common.h"

static RomList romList_ed0arom[] = {
    { 32, 93882, 130880, NULL, 1 },
    { 93914, 537, 1216, NULL, 1 }
};
RomFile RF_ed0arom[] = { { "\\DATA\\DATA04\\DATA19.DAT;1", romList_ed0arom, NULL, 94451, 2, 0xFFFFFFFF } };
