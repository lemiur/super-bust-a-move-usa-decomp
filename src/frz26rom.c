// frz26rom.c -- what is where in \DATA\DATA01\DATA0A.DAT, the pictures of frame z26

#include "common.h"

static RomList romList_frz26rom[] = {
    { 60, 68947, 328768, NULL, 1 },
    { 69007, 67290, 328768, NULL, 1 },
    { 136297, 54512, 328768, NULL, 1 },
    { 190809, 747, 2176, NULL, 1 },
    { 191556, 6433, 32896, NULL, 1 },
    { 197989, 5141, 17472, NULL, 1 },
    { 203130, 5754, 32896, NULL, 1 },
    { 208884, 5996, 32896, NULL, 1 },
    { 214880, 6861, 32896, NULL, 1 }
};
RomFile RF_frz26rom[] = { { "\\DATA\\DATA01\\DATA0A.DAT;1", romList_frz26rom, NULL, 221741, 9, 0xFFFFFFFF } };
