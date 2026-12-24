// bg12rom.c -- what is where in \DATA\DATA02\DATA0C.DAT, the pictures of background 12

#include "common.h"

static RomList romList_bg12rom[] = {
    { 44, 5790, 10112, NULL, 1 },
    { 5834, 3064, 8320, NULL, 1 },
    { 8898, 14053, 31872, NULL, 1 },
    { 22951, 177969, 328768, NULL, 1 },
    { 200920, 3309, 4000, NULL, 1 }
};
RomFile RF_bg12rom[] = { { "\\DATA\\DATA02\\DATA0C.DAT;1", romList_bg12rom, NULL, 204229, 5, 0xFFFFFFFF } };
