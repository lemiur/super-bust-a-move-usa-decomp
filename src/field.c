// field.c -- a player's field: the bubbles that hang, the ones that move, and the walls

#include "common.h"

// The original's own names, from the debug info
enum {
    F_HITORI_DE_PUZZLE_WIDE, F_HITORI_DE_PUZZLE_MIDDLE, F_HITORI_DE_PUZZLE_NORMAL, F_CPU_TAISEN_SIDE1,
    F_CPU_TAISEN_SIDE2, F_FUTARI_DE_TAISEN_SIDE1, F_FUTARI_DE_TAISEN_SIDE2
};

static void dispFieldShade(FIELD *field);

static const short fieldBubbleNumTbl[][2] = {
    { 17, 13 },
    { 11, 13 },
    { 8, 13 }
};
static const short fieldOffsetDtIndex[4][3][2] = {
    {
        { F_HITORI_DE_PUZZLE_WIDE },
        { F_HITORI_DE_PUZZLE_MIDDLE, F_HITORI_DE_PUZZLE_MIDDLE },
        { F_HITORI_DE_PUZZLE_NORMAL, F_HITORI_DE_PUZZLE_NORMAL }
    },
    {
        { F_CPU_TAISEN_SIDE1, F_CPU_TAISEN_SIDE2 },
        { F_CPU_TAISEN_SIDE1, F_CPU_TAISEN_SIDE2 },
        { F_CPU_TAISEN_SIDE1, F_CPU_TAISEN_SIDE2 }
    },
    {
        { F_FUTARI_DE_TAISEN_SIDE1, F_FUTARI_DE_TAISEN_SIDE2 },
        { F_FUTARI_DE_TAISEN_SIDE1, F_FUTARI_DE_TAISEN_SIDE2 },
        { F_FUTARI_DE_TAISEN_SIDE1, F_FUTARI_DE_TAISEN_SIDE2 }
    }
};
static const FieldOffsetDt fieldOffsetDt[] = {
    { -4336, -2944, -271, -184, 544, 384 },
    { -2800, -2944, -175, -184, 352, 384 },
    { -2032, -2944, -127, -184, 256, 384 },
    { -4608, -2944, -288, -184, 256, 392 },
    { 512, -2944, 32, -184, 256, 392 },
    { -4608, -2944, -288, -184, 256, 392 },
    { 512, -2944, 32, -184, 256, 392 }
};
static int fallConstByLevel[] = { 4, 3, 2, 2 };
static int fallConstCpu[] = { 2, 2, 2, 1, 2, 1, 2, 1, 2, 1 };
FIELD field[2];
static char c[256];

/*
================
initField
================
*/
void initField(int id, FIELD *field, int mode, int type, int side, u_char *mapdata, int frameeSet)
{
    int k;

    field->id = id;

    field->type = fieldOffsetDtIndex[mode][type][side];
    field->baseXp = fieldOffsetDt[field->type].xp;
    field->baseYp = fieldOffsetDt[field->type].yp;

    field->xnum = fieldBubbleNumTbl[type][0];
    field->ynum = fieldBubbleNumTbl[type][1];

    initBubbleWork(&field->bw, field, type, mapdata);
    initMBubbleWork(&field->mbw, field);
    initFramee(&frameControl, &field->framee, field);

    field->chainCheckLeftTime = 0;

    field->dlevel = 0;
    field->slevel = 0;
    field->sox = 0;
    field->dcount = 0;

    field->grayCount = 0;
    field->graySpeed = 0;

    k = bcount(checkBubbleKind(&field->bw));

    if (gameStatus.mode == CPU_TAISEN && fallConstCpu[gameStatus.round] == 2) {
        k <<= 1;
    }
    k += fallConstByLevel[gameConfig.level] + !(gameConfig.level != GL_HARD || checkBottomBubbleLine(&field->bw) <= 10);

    field->shotLimit = k;
    field->shotClock = field->shotClock0 = 0;
    field->destroyed = 0;

    field->attacking = 0;
    field->attackedNum = 0;
    field->chainEndFg = field->chainEndFg0 = 0;

    field->inChainReaction = 0;
    field->crnum = 0;
    field->nowFallingBubbles = 0;
    field->lastAttackLoc = 0;
}

/*
================
goField

One frame of a field.
================
*/
void goField(FIELD *field)
{
    initSolidWork(&field->sw);
    initBubbleChain(field);
    manageField(field);
    goMBubbleWork(&field->mbw);
    registFieldHit(field);
    registReflectHit(&field->bw);
    registDumperHit(&field->bw);
    checkBubbleWork(field, &field->mbw, &field->bw);
    checkBubble(field, &field->bw);
    checkBubbleRainbow(field, &field->bw, 0);
    checkChainReaction(field, &field->mbw);
    dispMBubbleWork(&field->mbw);
    goBubbleWork(&field->bw);
    dispFramee(&frameControl, &field->framee);
    dispBubbleWork(&field->bw);
    dispFieldShade(field);
}

static int attackPatternTbl1[] = { 1, 2, 4, 8, 16, 32, 64 };

static int attackPatternTbl2[] = { 3, 5, 6, 9, 10, 12, 17, 18, 20, 24, 33, 34, 36, 40, 48, 65, 66, 68, 72, 80, 96 };

static int attackPatternTbl3[] = {
    7, 11, 13, 14, 19, 21, 22, 25, 26, 28, 35, 37, 38, 41, 42, 44, 49, 50, 52, 56, 67, 69, 70, 73, 74, 76, 81, 82,
    84, 88, 97, 98, 100, 104, 112
};

static int attackPatternTbl4[] = {
    15, 23, 27, 29, 30, 39, 43, 45, 46, 51, 53, 54, 57, 58, 60, 71, 75, 77, 78, 83, 85, 86, 89, 90, 92, 99, 101,
    102, 105, 106, 108, 113, 114, 116, 120
};

static int attackPatternTbl5[] =
        { 31, 47, 55, 59, 61, 62, 79, 87, 91, 93, 94, 103, 107, 109, 110, 115, 117, 118, 121, 122, 124 };

static int attackPatternTbl6[] = { 63, 95, 111, 119, 123, 125, 126 };

static int attackPatternTbl7[] = { 127 };

static int attackPatternTbl[][2] = {
    { (int) attackPatternTbl1, 7 },
    { (int) attackPatternTbl2, 21 },
    { (int) attackPatternTbl3, 35 },
    { (int) attackPatternTbl4, 35 },
    { (int) attackPatternTbl5, 21 },
    { (int) attackPatternTbl6, 7 },
    { (int) attackPatternTbl7, 1 }
};

static const unsigned char abMOG[][8] = {
    { BT_BLACK, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM },
    { BT_BLACK, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM }
};

static const unsigned char abCATCH_KUN[][8] = {
    { BT_GREEN, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM },
    { BT_GREEN, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM }
};

static const unsigned char abPINKY[][8] = {
    { BT_BLACK, BT_RAINBOW, BT_RAINBOW, BT_RAINBOW, BT_RAINBOW, BT_RAINBOW, BT_RAINBOW, BT_RAINBOW },
    { BT_BLACK, BT_RAINBOW, BT_RAINBOW, BT_RAINBOW, BT_RAINBOW, BT_RAINBOW, BT_RAINBOW, BT_RAINBOW }
};

static const unsigned char abPUKADON[][8] = {
    { BT_BLACK, BT_OJAMA, BT_RED, BT_RED, BT_YELLOW, BT_YELLOW, BT_BLUE, BT_BLUE },
    { BT_BLACK, BT_PURPLE, BT_PURPLE, BT_YELLOW, BT_YELLOW, BT_GREEN, BT_GREEN, BT_OJAMA }
};

static const unsigned char abMISST[][8] = {
    { BT_BLACK, BT_OJAMA, BT_RAINBOW, BT_RAINBOW, BT_STAR, BT_RAINBOW, BT_RAINBOW, BT_OJAMA },
    { BT_BLACK, BT_OJAMA, BT_RED, BT_GREEN, BT_BLUE, BT_ORANGE, BT_YELLOW, BT_OJAMA }
};

static const unsigned char abMR_A[][8] = {
    { BT_BLUE, BT_YELLOW, BT_GREEN, BT_BLUE, BT_RED, BT_BLUE, BT_GREEN, BT_YELLOW },
    { BT_BLUE, BT_BLUE, BT_RED, BT_YELLOW, BT_GREEN, BT_YELLOW, BT_RED, BT_BLUE }
};

static const unsigned char abWOLO[][8] = {
    { BT_ORANGE, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM },
    { BT_ORANGE, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM, BT_RANDOM }
};

static const unsigned char abTOMYUM[][8] = {
    { BT_BLACK, BT_RED, BT_YELLOW, BT_GREEN, BT_RED, BT_YELLOW, BT_GREEN, BT_RED },
    { BT_BLACK, BT_GREEN, BT_RED, BT_YELLOW, BT_GREEN, BT_RED, BT_YELLOW, BT_GREEN }
};

static const unsigned char abFUNGILA[][8] = {
    { BT_BLACK, BT_BLACK, BT_BLUE, BT_BLACK, BT_RED, BT_BLACK, BT_YELLOW },
    { BT_BLACK, BT_BLACK, BT_RED, BT_BLACK, BT_YELLOW, BT_BLACK, BT_BLUE }
};

static const unsigned char abKATZE[][8] = {
    { BT_BLACK, BT_BLUE, BT_RED, BT_YELLOW, BT_GREEN, BT_PURPLE, BT_ORANGE, BT_WHITE },
    { BT_BLACK, BT_OJAMA, BT_RAINBOW, BT_OJAMA, BT_STAR, BT_OJAMA, BT_RAINBOW, BT_OJAMA }
};

int attackConstTbl[] = { 7168, 5120, 8192, 6144, 8192, 9216, 4096, 7168, 7168, 7168 };

static unsigned char *abTbl[] = {
    abKATZE[0], abMR_A[0], abCATCH_KUN[0], abMOG[0], abPUKADON[0], abMISST[0], abPINKY[0], abWOLO[0], abTOMYUM[0],
    abFUNGILA[0]
};

/*
================
manageField

What happens next: the ceiling or new lines come down, damage arrives, or a round is lost.
================
*/
void manageField(FIELD *field)
{
    int attack;

    if (field->chainCheckLeftTime) {
        if (!--field->chainCheckLeftTime) {
            field->chainCheckFg = 1;
        }
    }

    attack = 0;

    if (field->chainEndFg) {
        field->shotClock++;
        field->shotClock0++;
        field->chainEndFg = 0;

        if (checkBottom(&field->bw)) {
            if (gameStatus.lineOverFg == 0) {
                gameStatus.lineOverFg = 1;
                gameStatus.loser = field->id;
                field->graySpeed = 32;

                setActuator(field->id, AD_MISS);
                field->slevel = 0;
                field->shotClock = 0;
                stopActuatorBySerial(field->id, field->actSerial[0]);
                stopActuatorBySerial(field->id, field->actSerial[1]);
            }

            // RULE-EXCEPTION: R35, no braces: with them the r of SE_ON shares its place on the stack with another one
            if (gameStatus.mode == HITORI_DE_PUZZLE)
                SE_ON(SE_OUT);
        } else {
            switch (field->shotLimit - field->shotClock) {
            case 0:
                field->dlevel += 1;
                field->slevel = 0;
                stopActuatorBySerial(field->id, field->actSerial[1]);
                field->shotClock = 0;

                if (fallBubbleWork(&field->bw, NULL)) {
                    if (gameStatus.lineOverFg == 0) {
                        gameStatus.lineOverFg = 1;
                        gameStatus.loser = field->id;
                        field->graySpeed = 32;

                        setActuator(field->id, AD_MISS);
                        field->slevel = 0;
                        field->shotClock = 0;
                        stopActuatorBySerial(field->id, field->actSerial[0]);
                        stopActuatorBySerial(field->id, field->actSerial[1]);
                    }

                    // RULE-EXCEPTION: R35, no braces: with them the r of SE_ON shares its place on the stack with
                    // another one
                    if (gameStatus.mode == HITORI_DE_PUZZLE)
                        SE_ON(SE_OUT);
                } else {
                    int k;

                    k = bcount(checkBubbleKind(&field->bw));

                    if (gameStatus.mode == CPU_TAISEN && fallConstCpu[gameStatus.round] == 2) {
                        k <<= 1;
                    }
                    k += fallConstByLevel[gameConfig.level]
                            + !(gameConfig.level != GL_HARD || checkBottomBubbleLine(&field->bw) <= 10);

                    if (gameStatus.mode) {
                        k -= gameStatus.roundTimer / 1800;

                        if (k < 3) {
                            k = 3;
                        }
                    }
                    field->shotLimit = k;
                    if (pl[field->id].damage >> 4 != 0) {
                        attack = 1;
                    } else {
                        field->nextBubbleFg = 1;
                    }
                    setActuator(field->id, AD_FALL);
                }
                SE_ON(SE_BUBBLE_MOVE);
                break;
            case 1:
                if (pl[field->id].damage >> 4 != 0) {
                    attack = 1;
                } else {
                    field->nextBubbleFg = 1;
                }
                field->slevel = 2;
                stopActuatorBySerial(field->id, field->actSerial[0]);
                field->actSerial[1] = setActuator(field->id, AD_BIGSHAKE);
                break;
            case 2:
                if (pl[field->id].damage >> 4 != 0) {
                    attack = 1;
                } else {
                    field->nextBubbleFg = 1;
                }
                field->slevel = 1;
                field->actSerial[0] = setActuator(field->id, AD_SHAKE);
                break;
            default:
                if (pl[field->id].damage >> 4 != 0) {
                    attack = 1;
                } else {
                    field->nextBubbleFg = 1;
                }
                break;
            }
        }
    }

    if (gameStatus.mode == HITORI_DE_PUZZLE && checkClearBubble(&field->bw)) {
        gameStatus.roundClearFg = 1;
        releaseWaitingBubbles(&field->mbw);
    }

    if (field->slevel) {
        field->sox = ((frame & 2) - 1) * (field->slevel == 1 ? 16 : 32);
    } else {
        field->sox = 0;
    }
    {
        int oldGrayCount = field->grayCount;

        field->grayCount += field->graySpeed;

        if (field->grayCount >> 8 != 0 && oldGrayCount >> 8 != field->grayCount) {
            grayBubbleWork(&field->bw, oldGrayCount >> 8, (field->grayCount >> 8) - 1);
        }
    }

    if (attack) {
        int i;
        int power;
        int num;
        int method;    // unused in the original as well
        int bk;
        unsigned char (*ab)[8];
        unsigned char ball[8];

        power = pl[field->id].damage >> 4;
        if (power >= 8) {
            power = 7;
        }
        num = attackPatternTbl[power - 1][1];
        ab = (unsigned char (*)[8]) &abTbl[pl[field->id].op->type][(field->attackedNum & 1) * 8];

        bk = checkBubbleKind(&field->bw);

        for (i = 0; i < 7; i++) {
            if ((*ab)[i + 1] == 44) {
                ball[i] = brand(bk);
            } else {
                ball[i] = (*ab)[i + 1];
            }
        }
        if ((*ab)[0] == 0 || (*ab)[0] == 1) {
            if ((*ab)[0] == 0) {
                int loc = ((int *) attackPatternTbl[power - 1][0])[((krand() & 0x7FFF) * num) >> 15];

                for (i = 0; i < 7; i++) {
                    if ((loc >> i) & 1) {
                        newAttackMBubble(field, i, ball[i]);
                    }
                }
            } else {
                for (i = 0; i < power; i++) {
                    int id = (i + field->lastAttackLoc) % 7;

                    newAttackMBubble(field, id, ball[id]);
                    field->lastAttackLoc++;
                }
            }

            addDamage(&pl[field->id], -power << 4);
            SE_ON(SE_OJAMA);
            field->attacking = 1;
            field->attackNum = power;
            setActuator(field->id, AD_DAMAGE);
            field->attackedNum++;
        } else if ((*ab)[0] == 2 && power == 7) {
            field->dlevel += 1;
            bk = checkBubbleKind(&field->bw);

            for (i = 0; i < 8; i++) {
                ball[i] = brand(bk);
            }
            if (fallBubbleWork(&field->bw, ball)) {
                if (gameStatus.lineOverFg == 0) {
                    gameStatus.lineOverFg = 1;
                    gameStatus.loser = field->id;
                    field->graySpeed = 32;

                    setActuator(field->id, AD_MISS);
                    field->slevel = 0;
                    field->shotClock = 0;
                    stopActuatorBySerial(field->id, field->actSerial[0]);
                    stopActuatorBySerial(field->id, field->actSerial[1]);
                }

                if (gameStatus.mode == HITORI_DE_PUZZLE) {
                    SE_ON(SE_OUT);
                }
            } else {
                addDamage(&pl[field->id], -power << 4);
                setActuator(field->id, AD_MISS);
                field->attacking = 1;
                field->attackNum = power;
                field->nextBubbleFg = 1;
            }
        } else if ((*ab)[0] == 3) {
            if (power == 7) {
                field->dlevel += 1;
                bk = checkBubbleKind(&field->bw);

                for (i = 0; i < 8; i++) {
                    ball[i] = brand(bk);
                }
                if (fallBubbleWork(&field->bw, ball)) {
                    if (gameStatus.lineOverFg == 0) {
                        gameStatus.lineOverFg = 1;
                        gameStatus.loser = field->id;
                        field->graySpeed = 32;

                        setActuator(field->id, AD_MISS);
                        field->slevel = 0;
                        field->shotClock = 0;
                        stopActuatorBySerial(field->id, field->actSerial[0]);
                        stopActuatorBySerial(field->id, field->actSerial[1]);
                    }

                    if (gameStatus.mode == HITORI_DE_PUZZLE) {
                        SE_ON(SE_OUT);
                    }
                } else {
                    addDamage(&pl[field->id], -power << 4);
                    setActuator(field->id, AD_MISS);
                    field->attacking = 1;
                    field->attackNum = power;
                    field->nextBubbleFg = 1;
                }
            } else {
                int loc = ((int *) attackPatternTbl[power - 1][0])[((krand() & 0x7FFF) * num) >> 15];

                for (i = 0; i < 7; i++) {
                    if ((loc >> i) & 1) {
                        newAttackMBubble(field, i, ball[i]);
                    }
                }
                addDamage(&pl[field->id], -power << 4);
                SE_ON(SE_OJAMA);
                field->attacking = 1;
                field->attackNum = power;
                setActuator(field->id, AD_DAMAGE);
                field->attackedNum++;
            }
        } else {
            field->nextBubbleFg = 1;
        }
    }

    if (field->attacking) {
        if (field->attackNum == 0) {
            if (checkBottom(&field->bw)) {
                if (gameStatus.lineOverFg == 0) {
                    gameStatus.lineOverFg = 1;
                    gameStatus.loser = field->id;
                    field->graySpeed = 32;

                    setActuator(field->id, AD_MISS);
                    stopActuatorBySerial(field->id, field->actSerial[0]);
                    stopActuatorBySerial(field->id, field->actSerial[1]);
                    field->shotClock = 0;
                    field->slevel = 0;
                }

                if (gameStatus.mode == HITORI_DE_PUZZLE) {
                    SE_ON(SE_OUT);
                }
            } else {
                field->attacking = 0;
                field->nextBubbleFg = 1;
            }
        }
    }
}

/*
================
freeField
================
*/
void freeField(FIELD *field)
{
    freeBubbleWork(&field->bw);
}

static FIELDHIT fieldHitDtNormal[] = {
    { SWT_D, 0, 0, 4096, -2, 3 },
    { SWT_R, 0, 0, 8192, 0, 0 },
    { SWT_L, 4080, 0, 8192, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitDtMiddle[] = {
    { SWT_D, 0, 0, 5632, -2, 3 },
    { SWT_R, 0, 0, 8192, 0, 0 },
    { SWT_L, 5616, 0, 8192, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitDtWide[] = {
    { SWT_D, 0, 0, 8704, -2, 3 },
    { SWT_R, 0, 0, 8192, 0, 0 },
    { SWT_L, 8688, 0, 8192, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT *fieldHitDt[] = { fieldHitDtWide, fieldHitDtMiddle, fieldHitDtNormal };

static FIELDHIT fieldHitHDt00[] = {
    { SWT_D, 2592, 0, 1280, -2, 3 },
    { SWT_D, 1296, 1280, 2048, -2, 3 },
    { SWT_D, 0, 2048, 3584, -2, 4 },
    { SWT_D, 1296, 3584, 4352, -1, 3 },
    { SWT_D, 2592, 4352, 5632, -1, 3 },
    { SWT_R, 0, 2592, 8192, 0, 0 },
    { SWT_R, 1280, 1296, 2592, 0, 0 },
    { SWT_R, 2048, 0, 1296, 0, 0 },
    { SWT_L, 5632, 2592, 8192, 0, 0 },
    { SWT_L, 4352, 1296, 2592, 0, 0 },
    { SWT_L, 3584, 0, 1296, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt01[] = {
    { SWT_D, 1296, 1024, 3072, -2, 4 },
    { SWT_D, 2592, 3072, 5632, 0, 0 },
    { SWT_D, 0, 5632, 7680, -2, 4 },
    { SWT_R, 1024, 1296, 8192, 0, 0 },
    { SWT_R, 5632, 0, 2592, 0, 0 },
    { SWT_L, 3072, 1296, 2592, 0, 0 },
    { SWT_L, 7680, 0, 8192, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt02[] = {
    { SWT_D, 3888, 1024, 1536, -2, 3 },
    { SWT_D, 0, 1536, 4096, -2, 4 },
    { SWT_D, 3888, 4096, 4608, -1, 3 },
    { SWT_R, 1024, 3888, 8192, 0, 0 },
    { SWT_R, 1536, 0, 3888, 0, 0 },
    { SWT_L, 4608, 3888, 8192, 0, 0 },
    { SWT_L, 4096, 0, 3888, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt03[] = {
    { SWT_D, 3024, 1280, 2048, -2, 3 },
    { SWT_D, 2592, 2048, 6656, -2, 4 },
    { SWT_D, 3024, 6656, 7424, -1, 3 },
    { SWT_R, 1280, 3024, 8192, 0, 0 },
    { SWT_R, 2048, 2592, 3024, 0, 0 },
    { SWT_L, 7424, 3024, 8192, 0, 0 },
    { SWT_L, 6656, 2592, 3024, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt04[] = {
    { SWT_D, 0, 0, 1792, -2, 4 },
    { SWT_D, 3456, 1792, 2304, 0, 0 },
    { SWT_D, 0, 2304, 4096, -2, 4 },
    { SWT_R, 0, 0, 8192, 0, 0 },
    { SWT_R, 2304, 0, 3456, 0, 0 },
    { SWT_L, 4096, 0, 8192, 0, 0 },
    { SWT_L, 1792, 0, 3456, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt05[] = {
    { SWT_D, 3456, 0, 1792, -2, 3 },
    { SWT_D, 0, 1792, 4096, -2, 4 },
    { SWT_R, 0, 3456, 8192, 0, 0 },
    { SWT_R, 1792, 0, 3456, 0, 0 },
    { SWT_L, 4096, 0, 8192, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt06[] = {
    { SWT_D, 0, 0, 1024, -2, 4 },
    { SWT_D, 3888, 1024, 1536, 0, 0 },
    { SWT_D, 0, 1536, 2560, -2, 4 },
    { SWT_D, 3888, 2560, 3072, 0, 0 },
    { SWT_D, 0, 3072, 4096, -2, 4 },
    { SWT_R, 0, 0, 8192, 0, 0 },
    { SWT_R, 1536, 0, 3888, 0, 0 },
    { SWT_R, 3072, 0, 3888, 0, 0 },
    { SWT_L, 4096, 0, 8192, 0, 0 },
    { SWT_L, 2560, 0, 3888, 0, 0 },
    { SWT_L, 1024, 0, 3888, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt07[] = {
    { SWT_D, 2592, 0, 256, -2, 3 },
    { SWT_D, 2160, 256, 512, -2, 3 },
    { SWT_D, 1728, 512, 768, -2, 3 },
    { SWT_D, 1296, 768, 1024, -2, 3 },
    { SWT_D, 864, 1024, 1280, -2, 3 },
    { SWT_D, 432, 1280, 1536, -2, 3 },
    { SWT_D, 0, 1536, 2560, -2, 4 },
    { SWT_D, 432, 2560, 2816, -1, 3 },
    { SWT_D, 864, 2816, 3072, -1, 3 },
    { SWT_D, 1296, 3072, 3328, -1, 3 },
    { SWT_D, 1728, 3328, 3584, -1, 3 },
    { SWT_D, 2160, 3584, 3840, -1, 3 },
    { SWT_D, 2592, 3840, 4096, -1, 3 },
    { SWT_R, 0, 2592, 8192, 0, 0 },
    { SWT_R, 256, 2160, 2592, 0, 0 },
    { SWT_R, 512, 1728, 2160, 0, 0 },
    { SWT_R, 768, 1296, 1728, 0, 0 },
    { SWT_R, 1024, 864, 1296, 0, 0 },
    { SWT_R, 1312, 432, 864, 0, 0 },
    { SWT_R, 1536, 0, 432, 0, 0 },
    { SWT_L, 4096, 2592, 8192, 0, 0 },
    { SWT_L, 3840, 2160, 2592, 0, 0 },
    { SWT_L, 3584, 1728, 2160, 0, 0 },
    { SWT_L, 3328, 1296, 1728, 0, 0 },
    { SWT_L, 3072, 864, 1296, 0, 0 },
    { SWT_L, 2816, 432, 864, 0, 0 },
    { SWT_L, 2560, 0, 432, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt10[] = {
    { SWT_D, 0, 0, 1024, -2, 4 },
    { SWT_D, 3888, 1024, 1536, 0, 0 },
    { SWT_D, 0, 1536, 2560, -2, 4 },
    { SWT_D, 3888, 2560, 3072, 0, 0 },
    { SWT_D, 0, 3072, 4096, -2, 4 },
    { SWT_D, 3888, 4096, 4608, 0, 0 },
    { SWT_D, 0, 4608, 5632, -2, 4 },
    { SWT_R, 0, 0, 8192, 0, 0 },
    { SWT_R, 1536, 0, 3888, 0, 0 },
    { SWT_R, 3072, 0, 3888, 0, 0 },
    { SWT_R, 4608, 0, 3888, 0, 0 },
    { SWT_L, 5632, 0, 8192, 0, 0 },
    { SWT_L, 4096, 0, 3888, 0, 0 },
    { SWT_L, 2560, 0, 3888, 0, 0 },
    { SWT_L, 1024, 0, 3888, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt11[] = {
    { SWT_D, 0, 0, 1536, -2, 4 },
    { SWT_D, 3888, 1536, 2048, 0, 0 },
    { SWT_D, 0, 2048, 3584, -2, 4 },
    { SWT_D, 3888, 3584, 4096, 0, 0 },
    { SWT_D, 0, 4096, 5632, -2, 4 },
    { SWT_R, 0, 0, 8192, 0, 0 },
    { SWT_R, 2048, 0, 3888, 0, 0 },
    { SWT_R, 4096, 0, 3888, 0, 0 },
    { SWT_L, 5632, 0, 8192, 0, 0 },
    { SWT_L, 3584, 0, 3888, 0, 0 },
    { SWT_L, 1536, 0, 3888, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt14[] = {
    { SWT_D, 0, 0, 1536, -2, 4 },
    { SWT_D, 3888, 1536, 2048, 0, 0 },
    { SWT_D, 0, 2048, 3328, -2, 4 },
    { SWT_D, 3888, 3328, 3840, 0, 0 },
    { SWT_D, 0, 3840, 4864, -2, 4 },
    { SWT_D, 3888, 4864, 5376, 0, 0 },
    { SWT_D, 0, 5376, 6656, -2, 4 },
    { SWT_D, 3888, 6656, 7168, 0, 0 },
    { SWT_D, 0, 7168, 8704, -2, 4 },
    { SWT_R, 0, 0, 8192, 0, 0 },
    { SWT_R, 2048, 0, 3888, 0, 0 },
    { SWT_R, 3840, 0, 3888, 0, 0 },
    { SWT_R, 5376, 0, 3888, 0, 0 },
    { SWT_R, 7168, 0, 3888, 0, 0 },
    { SWT_L, 8704, 0, 8192, 0, 0 },
    { SWT_L, 6656, 0, 3888, 0, 0 },
    { SWT_L, 4864, 0, 3888, 0, 0 },
    { SWT_L, 3328, 0, 3888, 0, 0 },
    { SWT_L, 1536, 0, 3888, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT fieldHitHDt15[] = {
    { SWT_D, 4320, 0, 256, -2, 3 },
    { SWT_D, 3888, 256, 512, -2, 3 },
    { SWT_D, 3456, 512, 768, -2, 3 },
    { SWT_D, 3024, 768, 1024, -2, 3 },
    { SWT_D, 2592, 1024, 1280, -2, 3 },
    { SWT_D, 2160, 1280, 1536, -2, 3 },
    { SWT_D, 1728, 1536, 1792, -2, 3 },
    { SWT_D, 1296, 1792, 2048, -2, 3 },
    { SWT_D, 864, 2048, 2304, -2, 3 },
    { SWT_D, 432, 2304, 2560, -2, 3 },
    { SWT_D, 0, 2560, 6144, -2, 4 },
    { SWT_D, 432, 6144, 6400, -1, 3 },
    { SWT_D, 864, 6400, 6656, -1, 3 },
    { SWT_D, 1296, 6656, 6912, -1, 3 },
    { SWT_D, 1728, 6912, 7168, -1, 3 },
    { SWT_D, 2160, 7168, 7424, -1, 3 },
    { SWT_D, 2592, 7424, 7680, -1, 3 },
    { SWT_D, 3024, 7680, 7936, -1, 3 },
    { SWT_D, 3456, 7936, 8192, -1, 3 },
    { SWT_D, 3888, 8192, 8448, -1, 3 },
    { SWT_D, 4320, 8448, 8704, -1, 3 },
    { SWT_R, 0, 4320, 8192, 0, 0 },
    { SWT_R, 256, 3888, 4320, 0, 0 },
    { SWT_R, 512, 3456, 3888, 0, 0 },
    { SWT_R, 768, 3024, 3456, 0, 0 },
    { SWT_R, 1024, 2592, 3024, 0, 0 },
    { SWT_R, 1280, 2160, 2592, 0, 0 },
    { SWT_R, 1536, 1728, 2160, 0, 0 },
    { SWT_R, 1792, 1296, 1728, 0, 0 },
    { SWT_R, 2048, 864, 1296, 0, 0 },
    { SWT_R, 2304, 432, 864, 0, 0 },
    { SWT_R, 2560, 0, 432, 0, 0 },
    { SWT_L, 8704, 4320, 8192, 0, 0 },
    { SWT_L, 8448, 3888, 4320, 0, 0 },
    { SWT_L, 8192, 3456, 3888, 0, 0 },
    { SWT_L, 7936, 3024, 3456, 0, 0 },
    { SWT_L, 7680, 2592, 3024, 0, 0 },
    { SWT_L, 7424, 2160, 2592, 0, 0 },
    { SWT_L, 7168, 1728, 2160, 0, 0 },
    { SWT_L, 6912, 1296, 1728, 0, 0 },
    { SWT_L, 6656, 864, 1296, 0, 0 },
    { SWT_L, 6400, 432, 864, 0, 0 },
    { SWT_L, 6144, 0, 432, 0, 0 },
    { SWT_END, 0, 0, 0, 0, 0 }
};

static FIELDHIT *fieldHitHDt[] = {
    fieldHitHDt00, fieldHitHDt01, fieldHitHDt02, fieldHitHDt03, fieldHitHDt04, fieldHitHDt05, fieldHitHDt06,
    fieldHitHDt07, fieldHitHDt00, fieldHitHDt02, fieldHitHDt10, fieldHitHDt11, fieldHitHDt03, fieldHitHDt01,
    fieldHitHDt14, fieldHitHDt15
};

static FIELDMASK fieldMaskHDt00[] = {
    { 4, 0, 0, 0 },
    { 0, 0, 1280, 2592 },
    { 4352, 0, 1280, 2592 },
    { 1280, 0, 768, 1296 },
    { 3584, 0, 768, 1296 }
};

static FIELDMASK fieldMaskHDt01[] = {
    { 4, 0, 0, 0 },
    { 0, 0, 1024, 8192 },
    { 1024, 0, 2048, 1296 },
    { 3072, 0, 2560, 2592 },
    { 7680, 0, 1024, 8192 }
};

static FIELDMASK fieldMaskHDt02[] = {
    { 4, 0, 0, 0 },
    { 0, 0, 1024, 8192 },
    { 1024, 0, 512, 3888 },
    { 4096, 0, 512, 3888 },
    { 4608, 0, 1024, 8192 }
};

static FIELDMASK fieldMaskHDt03[] = {
    { 5, 0, 0, 0 },
    { 0, 0, 8704, 2592 },
    { 0, 2592, 1280, 8192 },
    { 7424, 2592, 1280, 8192 },
    { 1280, 2592, 768, 432 },
    { 6656, 2592, 768, 432 }
};

static FIELDMASK fieldMaskHDt04[] = {
    { 1, 0, 0, 0 },
    { 1792, 0, 512, 3456 }
};

static FIELDMASK fieldMaskHDt05[] = {
    { 1, 0, 0, 0 },
    { 0, 0, 1792, 3456 }
};

static FIELDMASK fieldMaskHDt06[] = {
    { 2, 0, 0, 0 },
    { 1024, 0, 512, 3888 },
    { 2560, 0, 512, 3888 }
};

static FIELDMASK fieldMaskHDt07[] = {
    { 12, 0, 0, 0 },
    { 0, 0, 256, 2592 },
    { 256, 0, 256, 2160 },
    { 512, 0, 256, 1728 },
    { 768, 0, 256, 1296 },
    { 1024, 0, 256, 864 },
    { 1280, 0, 256, 432 },
    { 2560, 0, 256, 432 },
    { 2816, 0, 256, 864 },
    { 3072, 0, 256, 1296 },
    { 3328, 0, 256, 1728 },
    { 3584, 0, 256, 2160 },
    { 3840, 0, 256, 2592 }
};

static FIELDMASK fieldMaskHDt10[] = {
    { 3, 0, 0, 0 },
    { 1024, 0, 512, 3888 },
    { 2560, 0, 512, 3888 },
    { 4096, 0, 512, 3888 }
};

static FIELDMASK fieldMaskHDt11[] = {
    { 2, 0, 0, 0 },
    { 1536, 0, 512, 3888 },
    { 3584, 0, 512, 3888 }
};

static FIELDMASK fieldMaskHDt14[] = {
    { 4, 0, 0, 0 },
    { 1536, 0, 512, 3888 },
    { 3328, 0, 512, 3888 },
    { 4864, 0, 512, 3888 },
    { 6656, 0, 512, 3888 }
};

static FIELDMASK fieldMaskHDt15[] = {
    { 20, 0, 0, 0 },
    { 0, 0, 256, 4320 },
    { 256, 0, 256, 3888 },
    { 512, 0, 256, 3456 },
    { 768, 0, 256, 3024 },
    { 1024, 0, 256, 2592 },
    { 1280, 0, 256, 2160 },
    { 1536, 0, 256, 1728 },
    { 1792, 0, 256, 1296 },
    { 2048, 0, 256, 864 },
    { 2304, 0, 256, 432 },
    { 6144, 0, 256, 432 },
    { 6400, 0, 256, 864 },
    { 6656, 0, 256, 1296 },
    { 6912, 0, 256, 1728 },
    { 7168, 0, 256, 2160 },
    { 7424, 0, 256, 2592 },
    { 7680, 0, 256, 3024 },
    { 7936, 0, 256, 3456 },
    { 8192, 0, 256, 3888 },
    { 8448, 0, 256, 4320 }
};

static FIELDMASK *fieldMaskHDt[] = {
    fieldMaskHDt00, fieldMaskHDt01, fieldMaskHDt02, fieldMaskHDt03, fieldMaskHDt04, fieldMaskHDt05, fieldMaskHDt06,
    fieldMaskHDt07, fieldMaskHDt00, fieldMaskHDt02, fieldMaskHDt10, fieldMaskHDt11, fieldMaskHDt03, fieldMaskHDt01,
    fieldMaskHDt14, fieldMaskHDt15
};

/*
================
registFieldHit

Adds the walls and the ceiling to the edges that a bubble is tested against.
================
*/
void registFieldHit(FIELD *field)
{
    int i;
    FIELDHIT *fdt;
    FIELDHIT *fdt0;
    int deg;
    int col;

    if (gameStatus.htype == -1) {
        fdt = fieldHitDt[gameStatus.type];
    } else {
        fdt = fieldHitHDt[gameStatus.htype];
    }

    fdt0 = fdt;

    deg = gameStatus.roundTimer * 4096;
    col = (int) ((cosf(ANG2RAD(deg)) + 1.0f) / 2.0f * 255.0f);

    if (col < 0) {
        col = 0;
    }
    if (col >= 256) {
        col = 255;
    }
    // guess: a long keeps the right side in one piece, as in the original
    col |= (long) (((255 - col) << 16) | (128 << 24));

    for (i = 0; fdt->type; i++, fdt++) {
        int ylim;
        int type;

        type = fdt->type;

        if (gameStatus.rtype) {
            type += 6;
        }

        if (gameStatus.mode && type == SWT_D) {
            type = SWT_DS;
        }
        registSolid(&field->sw, type, fdt->lim, fdt->min, fdt->max);

        switch (type) {
        case SWT_D:
        case SWT_DS:
        case SWT_DM:
            ttPutMonoSprite(mainOTP, &field->hl[i], col, ((field->baseXp + fdt->min) >> 4) + fdt->mo,
                    ((field->baseYp + fdt->lim) >> 4) - 2, PRIO_SOLID, ((fdt->max - fdt->min) >> 4) + fdt->ms, 3, 0);
            break;
        case SWT_U:
        case SWT_US:
        case SWT_UM:
            ttPutMonoSprite(mainOTP, &field->hl[i], col, ((field->baseXp + fdt->min) >> 4) + fdt->mo,
                    ((field->baseYp + fdt->lim) >> 4) - 1, PRIO_SOLID, ((fdt->max - fdt->min) >> 4) + fdt->ms, 3, 0);
            break;
        case SWT_R:
        case SWT_RM:
            if ((ylim = fdt->max) == 8192) {
                ylim = 6144;
            }
            ttPutMonoSprite(mainOTP, &field->hl[i], col, ((field->baseXp + fdt->lim) >> 4) - 2,
                    ((field->baseYp + fdt->min) >> 4) + fdt->mo, PRIO_SOLID, 3, ((ylim - fdt->min) >> 4) + fdt->ms, 0);
            break;
        case SWT_L:
        case SWT_LM:
            if ((ylim = fdt->max) == 8192) {
                ylim = 6144;
            }
            ttPutMonoSprite(mainOTP, &field->hl[i], col, ((field->baseXp + fdt->lim) >> 4) - 1,
                    ((field->baseYp + fdt->min) >> 4) + fdt->mo, PRIO_SOLID, 3, ((ylim - fdt->min) >> 4) + fdt->ms, 0);
            break;
        }
    }
}

int shadeAlphaChangeSw = 0;

int shadeAlphaNormalDt[] = {
    90, 80, 64, 64, 75, 74, 80, 60, 70, 70, 75, 90, 90, 75, 75, 75, 75, 128, 90, 50, 70, 64, 40, 75, 75, 50, 64
};

int shadeAlphaClassicDt[] = {
    70, 75, 75, 80, 90, 90, 50, 64, 80, 40, 75, 75, 75, 50, 75, 64, 75, 74, 128, 75, 64, 90, 70, 60, 64, 90, 75
};

/*
================
dispFieldShade

Darkens the field behind the bubbles.
================
*/
static void dispFieldShade(FIELD *field)
{
    int i;    // unused in the original as well
    int prims;
    int alpha;
    FieldOffsetDt *fo;

    fo = &fieldOffsetDt[field->type];

    setFieldShadeMask(shadeOTP, shadeOTZP, PRIO_FIELDSHADE_MASK, PRIO_FIELDSHADE_PRE, 0);

    if (shadeAlphaChangeSw && gameStatus.mode == HITORI_DE_PUZZLE) {
        long padrj = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

        if (gameStatus.submode == SM_NORMAL) {
            alpha = shadeAlphaNormalDt[gameStatus.zone];
            alpha += (padrj & 2 ? 1 : 0) - (padrj & 1 ? 1 : 0);
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha > 128) {
                alpha = 128;
            }
            shadeAlphaNormalDt[gameStatus.zone] = alpha;

            useFont(&normal_font);
            color(pFont->cols[COL_WHITE]);
            LOCATE(4, 4);
            pstr("shade alpha:");
            sprintf(c, "%d", alpha);
            color(pFont->cols[COL_GREEN]);
            pstr(c);
        } else if (gameStatus.submode == SM_CLASSIC) {
            alpha = shadeAlphaClassicDt[gameStatus.zone];
            alpha += (padrj & 2 ? 1 : 0) - (padrj & 1 ? 1 : 0);
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha > 128) {
                alpha = 128;
            }
            shadeAlphaClassicDt[gameStatus.zone] = alpha;

            useFont(&normal_font);
            color(pFont->cols[COL_WHITE]);
            LOCATE(4, 4);
            pstr("shade alpha:");
            sprintf(c, "%d", alpha);
            color(pFont->cols[COL_GREEN]);
            pstr(c);
        }
    }

    if (gameStatus.mode == HITORI_DE_PUZZLE) {
        if (gameStatus.submode == SM_NORMAL) {
            alpha = shadeAlphaNormalDt[gameStatus.zone];
        } else if (gameStatus.submode == SM_CLASSIC) {
            alpha = shadeAlphaClassicDt[gameStatus.zone];
        }
    }
    prims = setDefaultEnv(shadeOTP);
    prims += setSemiTrans0(shadeOTP, field->semi_env, SEMI_HALF, alpha);
    prims += ttPutMonoSprite(shadeOTP, &field->shade, 0xFFFFFFFF, fo->sxp, fo->syp, PRIO_FIELDSHADE, fo->sxs, fo->sys,
            64);
    ttAdd2OTZ(shadeOTZP, PRIO_FIELDSHADE, prims);
}

/*
================
getFieldCondition

-1 when the bubbles reach down to line 10, else 1.
================
*/
int getFieldCondition(FIELD *field)
{
    return checkBottomBubbleLine(&field->bw) >= 10 ? -1 : 1;
}

/*
================
setFieldShadeMask

Keeps the following pictures inside or outside of the field.
================
*/
void setFieldShadeMask(ttOT *otP, ttOTZ *otzP, int mask, int pre, int id)
{
    if (gameStatus.htype >= 0) {
        FIELDMASK *fm = fieldMaskHDt[gameStatus.htype];
        int fm_q = fm->x;

        fm++;

        if (fm_q) {
            int i;
            int prims;

            prims = setTest(otP, &field[0].test[1],
                    testInfo[0] | ((long) testInfo[1] << 1) | ((long) testInfo[2] << 4) | 0x2000
                    | ((long) testInfo[4] << 14) | ((long) testInfo[5] << 15) | ((long) testInfo[6] << 16)
                    | ((long) testInfo[7] << 17));

            for (i = 0; i < fm_q; i++, fm++) {
                prims += ttPutMonoSprite(otP, &field[0].shadeMask[id * 20 + i], 0, (field[0].baseXp + fm->x) >> 4,
                        (field[0].baseYp + fm->y) >> 4, mask, fm->sx >> 4, fm->sy >> 4, 0);
            }

            if (otP == shadeOTP) {
                ttAdd2OTZ(otzP, pre, prims);
            }
        }
    }
}
