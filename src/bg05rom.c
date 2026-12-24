// bg05rom.c -- what is where in \DATA\DATA02\DATA05.DAT, the pictures of background 5

#include "common.h"

static RomList romList_bg05rom[] = {
    { 32, 281911, 328768, NULL, 1 },
    { 281943, 3309, 4000, NULL, 1 }
};
RomFile RF_bg05rom[] = { { "\\DATA\\DATA02\\DATA05.DAT;1", romList_bg05rom, NULL, 285252, 2, 0xFFFFFFFF } };
