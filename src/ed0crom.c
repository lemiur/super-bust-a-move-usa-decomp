// ed0crom.c -- what is where in \DATA\DATA04\DATA1B.DAT, the pictures of ending c

#include "common.h"

static RomList romList_ed0crom[] = {
    { 32, 112295, 130880, NULL, 1 },
    { 112327, 537, 1216, NULL, 1 }
};
RomFile RF_ed0crom[] = { { "\\DATA\\DATA04\\DATA1B.DAT;1", romList_ed0crom, NULL, 112864, 2, 0xFFFFFFFF } };
