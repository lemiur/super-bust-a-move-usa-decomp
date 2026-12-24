// bg13rom.c -- what is where in \DATA\DATA02\DATA0D.DAT, the pictures of background 13

#include "common.h"

static RomList romList_bg13rom[] = {
    { 40, 323287, 328768, NULL, 1 },
    { 323327, 150223, 328768, NULL, 1 },
    { 473550, 255276, 328768, NULL, 1 },
    { 728826, 3309, 4000, NULL, 1 }
};
RomFile RF_bg13rom[] = { { "\\DATA\\DATA02\\DATA0D.DAT;1", romList_bg13rom, NULL, 732135, 4, 0xFFFFFFFF } };
