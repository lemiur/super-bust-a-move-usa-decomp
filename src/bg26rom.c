// bg26rom.c -- what is where in \DATA\DATA02\DATA1A.DAT, the pictures of background 26

#include "common.h"

static RomList romList_bg26rom[] = {
    { 44, 87496, 163968, NULL, 1 },
    { 87540, 13443, 32896, NULL, 1 },
    { 100983, 11641, 17904, NULL, 1 },
    { 112624, 6158, 12928, NULL, 1 },
    { 118782, 3309, 4000, NULL, 1 }
};
RomFile RF_bg26rom[] = { { "\\DATA\\DATA02\\DATA1A.DAT;1", romList_bg26rom, NULL, 122091, 5, 0xFFFFFFFF } };
