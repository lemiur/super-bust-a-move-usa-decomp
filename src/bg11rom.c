// bg11rom.c -- what is where in \DATA\DATA02\DATA0B.DAT, the pictures of background 11

#include "common.h"

static RomList romList_bg11rom[] = {
    { 52, 148056, 163968, NULL, 1 },
    { 148108, 7184, 21632, NULL, 1 },
    { 155292, 9133, 15488, NULL, 1 },
    { 164425, 14770, 30848, NULL, 1 },
    { 179195, 5358, 12416, NULL, 1 },
    { 184553, 8518, 18048, NULL, 1 },
    { 193071, 3309, 4000, NULL, 1 }
};
RomFile RF_bg11rom[] = { { "\\DATA\\DATA02\\DATA0B.DAT;1", romList_bg11rom, NULL, 196380, 7, 0xFFFFFFFF } };
