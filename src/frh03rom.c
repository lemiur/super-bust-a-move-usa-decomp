// frh03rom.c -- what is where in \DATA\DATA01\DATA0E.DAT, the pictures of frame h3

#include "common.h"

static RomList romList_frh03rom[] = {
    { 32, 63187, 328768, NULL, 1 },
    { 63219, 5141, 17472, NULL, 1 }
};
RomFile RF_frh03rom[] = { { "\\DATA\\DATA01\\DATA0E.DAT;1", romList_frh03rom, NULL, 68360, 2, 0xFFFFFFFF } };
