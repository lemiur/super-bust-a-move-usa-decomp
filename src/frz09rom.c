// frz09rom.c -- what is where in \DATA\DATA00\DATA17.DAT, the pictures of frame z9

#include "common.h"

static RomList romList_frz09rom[] = {
    { 44, 40667, 163968, NULL, 1 },
    { 40711, 39663, 163968, NULL, 1 },
    { 80374, 32331, 163968, NULL, 1 },
    { 112705, 747, 2176, NULL, 1 },
    { 113452, 5141, 17472, NULL, 1 }
};
RomFile RF_frz09rom[] = { { "\\DATA\\DATA00\\DATA17.DAT;1", romList_frz09rom, NULL, 118593, 5, 0xFFFFFFFF } };
