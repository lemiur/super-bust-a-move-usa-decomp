// frz23rom.c -- what is where in \DATA\DATA01\DATA07.DAT, the pictures of frame z23

#include "common.h"

static RomList romList_frz23rom[] = {
    { 44, 63887, 328768, NULL, 1 },
    { 63931, 63954, 328768, NULL, 1 },
    { 127885, 63650, 328768, NULL, 1 },
    { 191535, 747, 2176, NULL, 1 },
    { 192282, 5141, 17472, NULL, 1 }
};
RomFile RF_frz23rom[] = { { "\\DATA\\DATA01\\DATA07.DAT;1", romList_frz23rom, NULL, 197423, 5, 0xFFFFFFFF } };
