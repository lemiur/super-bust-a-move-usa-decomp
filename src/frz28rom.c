// frz28rom.c -- what is where in \DATA\DATA00\DATA02.DAT, the pictures of frame z28

#include "common.h"

static RomList romList_frz28rom[] = {
    { 44, 63040, 328768, NULL, 1 },
    { 63084, 63483, 328768, NULL, 1 },
    { 126567, 52692, 328768, NULL, 1 },
    { 179259, 5141, 17472, NULL, 1 },
    { 184400, 747, 2176, NULL, 1 }
};
RomFile RF_frz28rom[] = { { "\\DATA\\DATA00\\DATA02.DAT;1", romList_frz28rom, NULL, 185147, 5, 0xFFFFFFFF } };
