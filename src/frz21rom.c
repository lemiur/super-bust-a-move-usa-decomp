// frz21rom.c -- what is where in \DATA\DATA01\DATA05.DAT, the pictures of frame z21

#include "common.h"

static RomList romList_frz21rom[] = {
    { 68, 19916, 163968, NULL, 1 },
    { 19984, 19925, 163968, NULL, 1 },
    { 39909, 19920, 163968, NULL, 1 },
    { 59829, 747, 2176, NULL, 1 },
    { 60576, 4612, 10192, NULL, 1 },
    { 65188, 5141, 17472, NULL, 1 },
    { 70329, 4496, 10192, NULL, 1 },
    { 74825, 5773, 10192, NULL, 1 },
    { 80598, 3822, 10192, NULL, 1 },
    { 84420, 4738, 10192, NULL, 1 },
    { 89158, 4882, 10192, NULL, 1 }
};
RomFile RF_frz21rom[] = { { "\\DATA\\DATA01\\DATA05.DAT;1", romList_frz21rom, NULL, 94040, 11, 0xFFFFFFFF } };
