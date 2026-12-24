// bg07rom.c -- what is where in \DATA\DATA02\DATA07.DAT, the pictures of background 7

#include "common.h"

static RomList romList_bg07rom[] = {
    { 56, 68818, 163968, NULL, 1 },
    { 68874, 9131, 18560, NULL, 1 },
    { 78005, 3321, 4000, NULL, 1 },
    { 81326, 6777, 18560, NULL, 1 },
    { 88103, 7608, 11680, NULL, 1 },
    { 95711, 8701, 24192, NULL, 1 },
    { 104412, 18897, 60480, NULL, 1 },
    { 123309, 3309, 4000, NULL, 1 }
};
RomFile RF_bg07rom[] = { { "\\DATA\\DATA02\\DATA07.DAT;1", romList_bg07rom, NULL, 126618, 8, 0xFFFFFFFF } };
