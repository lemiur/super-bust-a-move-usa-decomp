// bg19rom.c -- what is where in \DATA\DATA02\DATA13.DAT, the pictures of background 19

#include "common.h"

static RomList romList_bg19rom[] = {
    { 48, 43056, 163968, NULL, 1 },
    { 43104, 15290, 80128, NULL, 1 },
    { 58394, 5613, 32896, NULL, 1 },
    { 64007, 2613, 9344, NULL, 1 },
    { 66620, 9202, 32896, NULL, 1 },
    { 75822, 3309, 4000, NULL, 1 }
};
RomFile RF_bg19rom[] = { { "\\DATA\\DATA02\\DATA13.DAT;1", romList_bg19rom, NULL, 79131, 6, 0xFFFFFFFF } };
