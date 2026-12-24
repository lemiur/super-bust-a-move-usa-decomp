// ed0from.c -- what is where in \DATA\DATA05\DATA00.DAT, the pictures of ending f

#include "common.h"

static RomList romList_ed0from[] = {
    { 32, 71965, 130880, NULL, 1 },
    { 71997, 537, 1216, NULL, 1 }
};
RomFile RF_ed0from[] = { { "\\DATA\\DATA05\\DATA00.DAT;1", romList_ed0from, NULL, 72534, 2, 0xFFFFFFFF } };
