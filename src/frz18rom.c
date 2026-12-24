// frz18rom.c -- what is where in \DATA\DATA01\DATA02.DAT, the pictures of frame z18

#include "common.h"

static RomList romList_frz18rom[] = {
    { 44, 747, 2176, NULL, 1 },
    { 791, 5141, 17472, NULL, 1 },
    { 5932, 62441, 328768, NULL, 1 },
    { 68373, 62395, 328768, NULL, 1 },
    { 130768, 62635, 328768, NULL, 1 }
};
RomFile RF_frz18rom[] = { { "\\DATA\\DATA01\\DATA02.DAT;1", romList_frz18rom, NULL, 193403, 5, 0xFFFFFFFF } };
