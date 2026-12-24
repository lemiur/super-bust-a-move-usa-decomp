// bg16rom.c -- what is where in \DATA\DATA02\DATA10.DAT, the pictures of background 16

#include "common.h"

static RomList romList_bg16rom[] = {
    { 32, 310575, 328768, NULL, 1 },
    { 310607, 3309, 4000, NULL, 1 }
};
RomFile RF_bg16rom[] = { { "\\DATA\\DATA02\\DATA10.DAT;1", romList_bg16rom, NULL, 313916, 2, 0xFFFFFFFF } };
