// frz07rom.c -- what is where in \DATA\DATA00\DATA15.DAT, the pictures of frame z7

#include "common.h"

static RomList romList_frz07rom[] = {
    { 44, 82568, 328768, NULL, 1 },
    { 82612, 76093, 328768, NULL, 1 },
    { 158705, 69732, 328768, NULL, 1 },
    { 228437, 747, 2176, NULL, 1 },
    { 229184, 5141, 17472, NULL, 1 }
};
RomFile RF_frz07rom[] = { { "\\DATA\\DATA00\\DATA15.DAT;1", romList_frz07rom, NULL, 234325, 5, 0xFFFFFFFF } };
