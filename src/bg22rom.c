// bg22rom.c -- what is where in \DATA\DATA02\DATA16.DAT, the pictures of background 22

#include "common.h"

static RomList romList_bg22rom[] = {
    { 48, 85917, 226368, NULL, 1 },
    { 85965, 80588, 131648, NULL, 1 },
    { 166553, 55811, 163968, NULL, 1 },
    { 222364, 37064, 131200, NULL, 1 },
    { 259428, 11452, 32896, NULL, 1 },
    { 270880, 3309, 4000, NULL, 1 }
};
RomFile RF_bg22rom[] = { { "\\DATA\\DATA02\\DATA16.DAT;1", romList_bg22rom, NULL, 274189, 6, 0xFFFFFFFF } };
