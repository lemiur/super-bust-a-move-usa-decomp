// effrom.c -- what is where in \DATA\DATA00\DATA0A.DAT, the pictures of the effects

#include "common.h"

static RomList romList_effrom[] = {
    { 112, 2294, 4224, NULL, 1 },
    { 2406, 280, 384, NULL, 1 },
    { 2686, 2713, 5184, NULL, 1 },
    { 5399, 1220, 2112, NULL, 1 },
    { 6619, 2862, 7328, NULL, 1 },
    { 9481, 317, 640, NULL, 1 },
    { 9798, 419, 1152, NULL, 1 },
    { 10217, 358, 1152, NULL, 1 },
    { 10575, 300, 1152, NULL, 1 },
    { 10875, 177, 384, NULL, 1 },
    { 11052, 679, 2688, NULL, 1 },
    { 11731, 1494, 4736, NULL, 1 },
    { 13225, 242, 640, NULL, 1 },
    { 13467, 272, 640, NULL, 1 },
    { 13739, 613, 1152, NULL, 1 },
    { 14352, 5182, 15040, NULL, 1 },
    { 19534, 1161, 2688, NULL, 1 },
    { 20695, 490, 2176, NULL, 1 },
    { 21185, 597, 2176, NULL, 1 },
    { 21782, 348, 704, NULL, 1 },
    { 22130, 2442, 5312, NULL, 1 },
    { 24572, 533, 704, NULL, 1 }
};
RomFile RF_effrom[] = { { "\\DATA\\DATA00\\DATA0A.DAT;1", romList_effrom, NULL, 25105, 22, 0xFFFFFFFF } };
