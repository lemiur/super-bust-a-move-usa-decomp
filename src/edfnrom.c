// edfnrom.c -- what is where in \DATA\DATA05\DATA02.DAT, the pictures of the common ending

#include "common.h"

static RomList romList_edfnrom[] = {
    { 44, 28621, 106624, NULL, 1 },
    { 28665, 34652, 106624, NULL, 1 },
    { 63317, 49781, 106624, NULL, 1 },
    { 113098, 1075, 4608, NULL, 1 },
    { 114173, 537, 1216, NULL, 1 }
};
RomFile RF_edfnrom[] = { { "\\DATA\\DATA05\\DATA02.DAT;1", romList_edfnrom, NULL, 114710, 5, 0xFFFFFFFF } };
