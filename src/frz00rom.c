// frz00rom.c -- what is where in \DATA\DATA00\DATA0E.DAT, the pictures of frame z0

#include "common.h"

static RomList romList_frz00rom[] = {
    { 44, 76978, 328768, NULL, 1 },
    { 77022, 30921, 163968, NULL, 1 },
    { 107943, 52845, 328768, NULL, 1 },
    { 160788, 747, 2176, NULL, 1 },
    { 161535, 5141, 17472, NULL, 1 }
};
RomFile RF_frz00rom[] = { { "\\DATA\\DATA00\\DATA0E.DAT;1", romList_frz00rom, NULL, 166676, 5, 0xFFFFFFFF } };
