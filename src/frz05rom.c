// frz05rom.c -- what is where in \DATA\DATA00\DATA13.DAT, the pictures of frame z5

#include "common.h"

static RomList romList_frz05rom[] = {
    { 44, 22064, 163968, NULL, 1 },
    { 22108, 22118, 163968, NULL, 1 },
    { 44226, 22213, 163968, NULL, 1 },
    { 66439, 747, 2176, NULL, 1 },
    { 67186, 5141, 17472, NULL, 1 }
};
RomFile RF_frz05rom[] = { { "\\DATA\\DATA00\\DATA13.DAT;1", romList_frz05rom, NULL, 72327, 5, 0xFFFFFFFF } };
