// bg24rom.c -- what is where in \DATA\DATA02\DATA18.DAT, the pictures of background 24

#include "common.h"

static RomList romList_bg24rom[] = {
    { 2048, 328768, 328768, NULL, 1 },
    { 330816, 257894, 328768, NULL, 1 },
    { 588710, 216121, 328768, NULL, 1 },
    { 804831, 3309, 4000, NULL, 1 }
};
RomFile RF_bg24rom[] = { { "\\DATA\\DATA02\\DATA18.DAT;1", romList_bg24rom, NULL, 808140, 4, 0xFFFFFFFF } };
