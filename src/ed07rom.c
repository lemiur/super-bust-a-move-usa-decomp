// ed07rom.c -- what is where in \DATA\DATA04\DATA16.DAT, the pictures of ending 7

#include "common.h"

static RomList romList_ed07rom[] = {
    { 32, 35019, 92288, NULL, 1 },
    { 35051, 537, 1216, NULL, 1 }
};
RomFile RF_ed07rom[] = { { "\\DATA\\DATA04\\DATA16.DAT;1", romList_ed07rom, NULL, 35588, 2, 0xFFFFFFFF } };
