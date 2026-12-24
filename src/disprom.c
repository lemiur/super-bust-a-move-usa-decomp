// disprom.c -- what is where in \DATA\DATA00\DATA0B.DAT, the pictures of the display around the field

#include "common.h"

static RomList romList_disprom[] = {
    { 60, 4334, 8192, NULL, 1 },
    { 4394, 3337, 11328, NULL, 1 },
    { 7731, 2278, 6208, NULL, 1 },
    { 10009, 2693, 9280, NULL, 1 },
    { 12702, 3126, 9280, NULL, 1 },
    { 15828, 726, 1216, NULL, 1 },
    { 16554, 471, 704, NULL, 1 },
    { 17025, 471, 704, NULL, 1 },
    { 17496, 478, 576, NULL, 1 }
};
RomFile RF_disprom[] = { { "\\DATA\\DATA00\\DATA0B.DAT;1", romList_disprom, NULL, 17974, 9, 0xFFFFFFFF } };
