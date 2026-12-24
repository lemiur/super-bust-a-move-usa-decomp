// bg18rom.c -- what is where in \DATA\DATA02\DATA12.DAT, the pictures of background 18

#include "common.h"

static RomList romList_bg18rom[] = {
    { 44, 109921, 328768, NULL, 1 },
    { 109965, 9574, 59824, NULL, 1 },
    { 119539, 24271, 65600, NULL, 1 },
    { 143810, 1600, 5328, NULL, 1 },
    { 145410, 3309, 4000, NULL, 1 }
};
RomFile RF_bg18rom[] = { { "\\DATA\\DATA02\\DATA12.DAT;1", romList_bg18rom, NULL, 148719, 5, 0xFFFFFFFF } };
