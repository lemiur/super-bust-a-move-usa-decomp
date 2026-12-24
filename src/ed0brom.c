// ed0brom.c -- what is where in \DATA\DATA04\DATA1A.DAT, the pictures of ending b

#include "common.h"

static RomList romList_ed0brom[] = {
    { 32, 120787, 130880, NULL, 1 },
    { 120819, 537, 1216, NULL, 1 }
};
RomFile RF_ed0brom[] = { { "\\DATA\\DATA04\\DATA1A.DAT;1", romList_ed0brom, NULL, 121356, 2, 0xFFFFFFFF } };
