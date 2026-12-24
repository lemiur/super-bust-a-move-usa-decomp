// frz12rom.c -- what is where in \DATA\DATA00\DATA1A.DAT, the pictures of frame z12

#include "common.h"

static RomList romList_frz12rom[] = {
    { 72, 85935, 328768, NULL, 1 },
    { 86007, 80278, 328768, NULL, 1 },
    { 166285, 58788, 328768, NULL, 1 },
    { 225073, 747, 2176, NULL, 1 },
    { 225820, 5141, 17472, NULL, 1 },
    { 230961, 7572, 46336, NULL, 1 },
    { 238533, 7325, 46336, NULL, 1 },
    { 245858, 36349, 93504, NULL, 1 },
    { 282207, 6961, 46336, NULL, 1 },
    { 289168, 7595, 46336, NULL, 1 },
    { 296763, 42299, 93504, NULL, 1 },
    { 339062, 6934, 46336, NULL, 1 }
};
RomFile RF_frz12rom[] = { { "\\DATA\\DATA00\\DATA1A.DAT;1", romList_frz12rom, NULL, 345996, 12, 0xFFFFFFFF } };
