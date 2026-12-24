// ed0grom.c -- what is where in \DATA\DATA05\DATA01.DAT, the pictures of ending g

#include "common.h"

static RomList romList_ed0grom[] = {
    { 32, 122790, 130880, NULL, 1 },
    { 122822, 537, 1216, NULL, 1 }
};
RomFile RF_ed0grom[] = { { "\\DATA\\DATA05\\DATA01.DAT;1", romList_ed0grom, NULL, 123359, 2, 0xFFFFFFFF } };
