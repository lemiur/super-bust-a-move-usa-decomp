// bg15rom.c -- what is where in \DATA\DATA02\DATA0F.DAT, the pictures of background 15

#include "common.h"

static RomList romList_bg15rom[] = {
    { 32, 220354, 328768, NULL, 1 },
    { 220386, 3309, 4000, NULL, 1 }
};
RomFile RF_bg15rom[] = { { "\\DATA\\DATA02\\DATA0F.DAT;1", romList_bg15rom, NULL, 223695, 2, 0xFFFFFFFF } };
