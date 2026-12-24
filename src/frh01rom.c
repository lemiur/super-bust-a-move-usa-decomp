// frh01rom.c -- what is where in \DATA\DATA01\DATA0C.DAT, the pictures of frame h1

#include "common.h"

static RomList romList_frh01rom[] = {
    { 32, 76038, 328768, NULL, 1 },
    { 76070, 5141, 17472, NULL, 1 }
};
RomFile RF_frh01rom[] = { { "\\DATA\\DATA01\\DATA0C.DAT;1", romList_frh01rom, NULL, 81211, 2, 0xFFFFFFFF } };
