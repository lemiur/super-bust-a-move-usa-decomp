// overrom.c -- what is where in \DATA\DATA00\DATA0D.DAT, the pictures of the game over screen

#include "common.h"

static RomList romList_overrom[] = {
    { 72, 48210, 166464, NULL, 1 },
    { 48282, 8501, 33344, NULL, 1 },
    { 56783, 5050, 15424, NULL, 1 },
    { 61833, 7614, 27840, NULL, 1 },
    { 69447, 5660, 18368, NULL, 1 },
    { 75107, 8822, 26688, NULL, 1 },
    { 83929, 5896, 19008, NULL, 1 },
    { 89825, 5696, 19520, NULL, 1 },
    { 95521, 5918, 18368, NULL, 1 },
    { 101439, 7978, 10304, NULL, 1 },
    { 109417, 63033, 163968, NULL, 1 },
    { 172450, 99, 192, NULL, 1 }
};
RomFile RF_overrom[] = { { "\\DATA\\DATA00\\DATA0D.DAT;1", romList_overrom, NULL, 172549, 12, 0xFFFFFFFF } };
