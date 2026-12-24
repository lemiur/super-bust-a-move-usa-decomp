// se06rom.c -- what is where in \DATA\DATA03\DATA13.DAT, the sounds of set 6

#include "common.h"

static RomList romList_se06rom[] = {
    { 2048, 66368, 66368, NULL, 5 },
    { 68416, 1059, 7712, NULL, 4 }
};
RomFile RF_se06rom[] = { { "\\DATA\\DATA03\\DATA13.DAT;1", romList_se06rom, NULL, 69475, 2, 0xFFFFFFFF } };
