// frz27rom.c -- what is where in \DATA\DATA02\DATA1D.DAT, the pictures of frame z27

#include "common.h"

static RomList romList_frz27rom[] = {
    { 44, 28954, 163968, NULL, 1 },
    { 28998, 30753, 163968, NULL, 1 },
    { 59751, 31511, 163968, NULL, 1 },
    { 91262, 747, 2176, NULL, 1 },
    { 92009, 5141, 17472, NULL, 1 }
};
RomFile RF_frz27rom[] = { { "\\DATA\\DATA02\\DATA1D.DAT;1", romList_frz27rom, NULL, 97150, 5, 0xFFFFFFFF } };
