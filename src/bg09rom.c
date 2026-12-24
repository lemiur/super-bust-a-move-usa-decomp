// bg09rom.c -- what is where in \DATA\DATA02\DATA09.DAT, the pictures of background 9

#include "common.h"

static RomList romList_bg09rom[] = {
    { 36, 113980, 163968, NULL, 1 },
    { 114016, 89947, 163968, NULL, 1 },
    { 203963, 3309, 4000, NULL, 1 }
};
RomFile RF_bg09rom[] = { { "\\DATA\\DATA02\\DATA09.DAT;1", romList_bg09rom, NULL, 207272, 3, 0xFFFFFFFF } };
