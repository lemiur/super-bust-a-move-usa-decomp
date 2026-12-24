// frz03rom.c -- what is where in \DATA\DATA00\DATA11.DAT, the pictures of frame z3

#include "common.h"

static RomList romList_frz03rom[] = {
    { 44, 25878, 163968, NULL, 1 },
    { 25922, 24521, 163968, NULL, 1 },
    { 50443, 22477, 163968, NULL, 1 },
    { 72920, 747, 2176, NULL, 1 },
    { 73667, 5141, 17472, NULL, 1 }
};
RomFile RF_frz03rom[] = { { "\\DATA\\DATA00\\DATA11.DAT;1", romList_frz03rom, NULL, 78808, 5, 0xFFFFFFFF } };
