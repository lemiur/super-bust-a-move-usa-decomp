// bg14rom.c -- what is where in \DATA\DATA02\DATA0E.DAT, the pictures of background 14

#include "common.h"

static RomList romList_bg14rom[] = {
    { 36, 268858, 328768, NULL, 1 },
    { 268894, 257866, 328768, NULL, 1 },
    { 526760, 3309, 4000, NULL, 1 }
};
RomFile RF_bg14rom[] = { { "\\DATA\\DATA02\\DATA0E.DAT;1", romList_bg14rom, NULL, 530069, 3, 0xFFFFFFFF } };
