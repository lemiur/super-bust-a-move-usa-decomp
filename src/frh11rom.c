// frh11rom.c -- what is where in \DATA\DATA01\DATA16.DAT, the pictures of frame h11

#include "common.h"

static RomList romList_frh11rom[] = {
    { 44, 20119, 163968, NULL, 1 },
    { 20163, 19416, 163968, NULL, 1 },
    { 39579, 5801, 8320, NULL, 1 },
    { 45380, 5471, 8320, NULL, 1 },
    { 50851, 5141, 17472, NULL, 1 }
};
RomFile RF_frh11rom[] = { { "\\DATA\\DATA01\\DATA16.DAT;1", romList_frh11rom, NULL, 55992, 5, 0xFFFFFFFF } };
