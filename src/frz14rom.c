// frz14rom.c -- what is where in \DATA\DATA00\DATA1C.DAT, the pictures of frame z14

#include "common.h"

static RomList romList_frz14rom[] = {
    { 44, 25126, 163968, NULL, 1 },
    { 25170, 24324, 163968, NULL, 1 },
    { 49494, 21904, 163968, NULL, 1 },
    { 71398, 747, 2176, NULL, 1 },
    { 72145, 5141, 17472, NULL, 1 }
};
RomFile RF_frz14rom[] = { { "\\DATA\\DATA00\\DATA1C.DAT;1", romList_frz14rom, NULL, 77286, 5, 0xFFFFFFFF } };
