// frh02rom.c -- what is where in \DATA\DATA01\DATA0D.DAT, the pictures of frame h2

#include "common.h"

static RomList romList_frh02rom[] = {
    { 32, 82407, 328768, NULL, 1 },
    { 82439, 5141, 17472, NULL, 1 }
};
RomFile RF_frh02rom[] = { { "\\DATA\\DATA01\\DATA0D.DAT;1", romList_frh02rom, NULL, 87580, 2, 0xFFFFFFFF } };
