// ed0erom.c -- what is where in \DATA\DATA04\DATA1D.DAT, the pictures of ending e

#include "common.h"

static RomList romList_ed0erom[] = {
    { 32, 81489, 130880, NULL, 1 },
    { 81521, 537, 1216, NULL, 1 }
};
RomFile RF_ed0erom[] = { { "\\DATA\\DATA04\\DATA1D.DAT;1", romList_ed0erom, NULL, 82058, 2, 0xFFFFFFFF } };
