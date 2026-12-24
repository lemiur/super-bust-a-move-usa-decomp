// bubble.c -- the bubbles: those that hang, those that fly or fall, what they hit and what they set off

#include "common.h"

// The original's own names, from the debug info
enum {
    Rom_c_tim_bmonoc00_tm2, Rom_c_tim_bdekaa00_tm2, Rom_c_tim_bdekaa01_tm2, Rom_c_tim_bdekab00_tm2,
    Rom_c_tim_bdekab01_tm2, Rom_c_tim_sblock00_tm2, Rom_c_tim_sblock01_tm2, Rom_c_tim_sblockb0_tm2,
    Rom_c_tim_sblockb1_tm2, Rom_c_tim_bkant00_tm2, Rom_c_tim_bkant01_tm2, Rom_c_tim_hblock00_tm2,
    Rom_c_tim_hblock01_tm2, Rom_c_tim_danpaa00_tm2, Rom_c_tim_danpab00_tm2, Rom_c_tim_bkogekj0_tm2, Rom_c
};

enum {
    Rom_0_tim_bdbla000_tm2 = 16, Rom_0_tim_bdblu000_tm2, Rom_0_tim_bdgre000_tm2, Rom_0_tim_bdora000_tm2,
    Rom_0_tim_bdred000_tm2, Rom_0_tim_bdwhi000_tm2, Rom_0_tim_bdyel000_tm2, Rom_0_tim_bdpua000_tm2,
    Rom_0_tim_bcbbla00_tm2, Rom_0_tim_bcbblu00_tm2, Rom_0_tim_bcbgre00_tm2, Rom_0_tim_bcbora00_tm2,
    Rom_0_tim_bcbred00_tm2, Rom_0_tim_bcbwhi00_tm2, Rom_0_tim_bcbyel00_tm2, Rom_0_tim_bcbpur00_tm2,
    Rom_0_tim_bstara00_tm2, Rom_0_tim_b_toumei_tm2, Rom_0_tim_braina00_tm2, Rom_0_tim_brainb00_tm2,
    Rom_0_tim_oblock01_tm2, Rom_0_tim_oj_danb_tm2, Rom_0_tim_oj_danr_tm2
};

static void cpb();

int ccc = 0;
static char c[255];
HITINFO hitinfo[64];
static unsigned char getBubbleStatusResult[7];

/*
================
dummy
================
*/
void dummy(void)
{
}

static const HFwall HFwallDt4[] = {
    { 1, 7, 8 },
    { 2, 7, 8 },
    { 3, 7, 8 },
    { 4, 7, 8 },
    { 5, 7, 8 },
    { 6, 7, 8 },
    { 7, 7, 8 },
    { 8, 7, 8 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt5[] = {
    { 1, 0, 6 },
    { 2, 0, 6 },
    { 3, 0, 6 },
    { 4, 0, 6 },
    { 5, 0, 6 },
    { 6, 0, 6 },
    { 7, 0, 6 },
    { 8, 0, 6 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt6[] = {
    { 1, 4, 5 },
    { 1, 10, 11 },
    { 2, 4, 5 },
    { 2, 10, 11 },
    { 3, 4, 5 },
    { 3, 10, 11 },
    { 4, 4, 5 },
    { 4, 10, 11 },
    { 5, 4, 5 },
    { 5, 10, 11 },
    { 6, 4, 5 },
    { 6, 10, 11 },
    { 7, 4, 5 },
    { 7, 10, 11 },
    { 8, 4, 5 },
    { 8, 10, 11 },
    { 9, 4, 5 },
    { 9, 10, 11 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt7[] = {
    { 1, 0, 5 },
    { 1, 10, 15 },
    { 2, 0, 4 },
    { 2, 11, 15 },
    { 3, 0, 3 },
    { 3, 12, 15 },
    { 4, 0, 2 },
    { 4, 13, 15 },
    { 5, 0, 1 },
    { 5, 14, 15 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt8[] = {
    { 1, 0, 7 },
    { 1, 14, 21 },
    { 2, 0, 7 },
    { 2, 14, 21 },
    { 3, 0, 7 },
    { 3, 14, 21 },
    { 4, 0, 4 },
    { 4, 17, 21 },
    { 5, 0, 4 },
    { 5, 17, 21 },
    { 6, 0, 4 },
    { 6, 17, 21 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt9[] = {
    { 1, 0, 5 },
    { 1, 16, 21 },
    { 2, 0, 5 },
    { 2, 16, 21 },
    { 3, 0, 5 },
    { 3, 16, 21 },
    { 4, 0, 5 },
    { 4, 16, 21 },
    { 5, 0, 5 },
    { 5, 16, 21 },
    { 6, 0, 5 },
    { 6, 16, 21 },
    { 7, 0, 5 },
    { 7, 16, 21 },
    { 8, 0, 5 },
    { 8, 16, 21 },
    { 9, 0, 5 },
    { 9, 16, 21 },
    { 10, 0, 3 },
    { 10, 18, 21 },
    { 11, 0, 3 },
    { 11, 18, 21 },
    { 12, 0, 3 },
    { 12, 18, 21 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt10[] = {
    { 1, 4, 5 },
    { 1, 10, 11 },
    { 1, 16, 17 },
    { 2, 4, 5 },
    { 2, 10, 11 },
    { 2, 16, 17 },
    { 3, 4, 5 },
    { 3, 10, 11 },
    { 3, 16, 17 },
    { 4, 4, 5 },
    { 4, 10, 11 },
    { 4, 16, 17 },
    { 5, 4, 5 },
    { 5, 10, 11 },
    { 5, 16, 17 },
    { 6, 4, 5 },
    { 6, 10, 11 },
    { 6, 16, 17 },
    { 7, 4, 5 },
    { 7, 10, 11 },
    { 7, 16, 17 },
    { 8, 4, 5 },
    { 8, 10, 11 },
    { 8, 16, 17 },
    { 9, 4, 5 },
    { 9, 10, 11 },
    { 9, 16, 17 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt11[] = {
    { 1, 6, 7 },
    { 1, 14, 15 },
    { 2, 6, 7 },
    { 2, 14, 15 },
    { 3, 6, 7 },
    { 3, 14, 15 },
    { 4, 6, 7 },
    { 4, 14, 15 },
    { 5, 6, 7 },
    { 5, 14, 15 },
    { 6, 6, 7 },
    { 6, 14, 15 },
    { 7, 6, 7 },
    { 7, 14, 15 },
    { 8, 6, 7 },
    { 8, 14, 15 },
    { 9, 6, 7 },
    { 9, 14, 15 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt12[] = {
    { 1, 0, 33 },
    { 2, 0, 33 },
    { 3, 0, 33 },
    { 4, 0, 33 },
    { 5, 0, 33 },
    { 6, 0, 33 },
    { 7, 0, 7 },
    { 7, 26, 33 },
    { 8, 0, 4 },
    { 8, 29, 33 },
    { 9, 0, 4 },
    { 9, 29, 33 },
    { 10, 0, 4 },
    { 10, 29, 33 },
    { 11, 0, 4 },
    { 11, 29, 33 },
    { 12, 0, 4 },
    { 12, 29, 33 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt13[] = {
    { 1, 0, 21 },
    { 1, 30, 33 },
    { 2, 0, 21 },
    { 2, 30, 33 },
    { 3, 0, 21 },
    { 3, 30, 33 },
    { 4, 0, 3 },
    { 4, 12, 21 },
    { 4, 30, 33 },
    { 5, 0, 3 },
    { 5, 12, 21 },
    { 5, 30, 33 },
    { 6, 0, 3 },
    { 6, 12, 21 },
    { 6, 30, 33 },
    { 7, 0, 3 },
    { 7, 30, 33 },
    { 8, 0, 3 },
    { 8, 30, 33 },
    { 9, 0, 3 },
    { 9, 30, 33 },
    { 10, 0, 3 },
    { 10, 30, 33 },
    { 11, 0, 3 },
    { 11, 30, 33 },
    { 12, 0, 3 },
    { 12, 30, 33 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt14[] = {
    { 1, 6, 7 },
    { 1, 13, 14 },
    { 1, 19, 20 },
    { 1, 26, 27 },
    { 2, 6, 7 },
    { 2, 13, 14 },
    { 2, 19, 20 },
    { 2, 26, 27 },
    { 3, 6, 7 },
    { 3, 13, 14 },
    { 3, 19, 20 },
    { 3, 26, 27 },
    { 4, 6, 7 },
    { 4, 13, 14 },
    { 4, 19, 20 },
    { 4, 26, 27 },
    { 5, 6, 7 },
    { 5, 13, 14 },
    { 5, 19, 20 },
    { 5, 26, 27 },
    { 6, 6, 7 },
    { 6, 13, 14 },
    { 6, 19, 20 },
    { 6, 26, 27 },
    { 7, 6, 7 },
    { 7, 13, 14 },
    { 7, 19, 20 },
    { 7, 26, 27 },
    { 8, 6, 7 },
    { 8, 13, 14 },
    { 8, 19, 20 },
    { 8, 26, 27 },
    { 9, 6, 7 },
    { 9, 13, 14 },
    { 9, 19, 20 },
    { 9, 26, 27 },
    { -1, 0, 0 }
};

static const HFwall HFwallDt15[] = {
    { 1, 0, 9 },
    { 1, 24, 33 },
    { 2, 0, 8 },
    { 2, 25, 33 },
    { 3, 0, 7 },
    { 3, 26, 33 },
    { 4, 0, 6 },
    { 4, 27, 33 },
    { 5, 0, 5 },
    { 5, 28, 33 },
    { 6, 0, 4 },
    { 6, 29, 33 },
    { 7, 0, 3 },
    { 7, 30, 33 },
    { 8, 0, 2 },
    { 8, 31, 33 },
    { 9, 0, 1 },
    { 9, 32, 33 },
    { 10, 0, 0 },
    { 10, 33, 33 },
    { -1, 0, 0 }
};

static HFwall *HFwallDt[] = {
    HFwallDt8, HFwallDt13, HFwallDt9, HFwallDt12, HFwallDt4, HFwallDt5, HFwallDt6, HFwallDt7, HFwallDt8, HFwallDt9,
    HFwallDt10, HFwallDt11, HFwallDt12, HFwallDt13, HFwallDt14, HFwallDt15
};

short bubble_danpab00_rom = Rom_c_tim_danpab00_tm2;

static const int bubbleRomTbl0[] = {
    Rom_ballrom_tim_bmonoc00_tm2, Rom_ballrom_tim_bdekaa00_tm2, Rom_ballrom_tim_bdekaa01_tm2,
    Rom_ballrom_tim_bdekab00_tm2, Rom_ballrom_tim_bdekab01_tm2, Rom_ballrom_tim_sblock00_tm2,
    Rom_ballrom_tim_sblock01_tm2, Rom_ballrom_tim_sblockb0_tm2, Rom_ballrom_tim_sblockb1_tm2,
    Rom_ballrom_tim_bkant00_tm2, Rom_ballrom_tim_bkant01_tm2, Rom_ballrom_tim_hblock00_tm2,
    Rom_ballrom_tim_hblock01_tm2, Rom_ballrom_tim_danpaa00_tm2, Rom_ballrom_tim_danpab00_tm2,
    Rom_ballrom_tim_bkogekj0_tm2, Rom_ballrom_tim_bdbla000_tm2, Rom_ballrom_tim_bdblu000_tm2,
    Rom_ballrom_tim_bdgre000_tm2, Rom_ballrom_tim_bdora000_tm2, Rom_ballrom_tim_bdred000_tm2,
    Rom_ballrom_tim_bdwhi000_tm2, Rom_ballrom_tim_bdyel000_tm2, Rom_ballrom_tim_bdpua000_tm2,
    Rom_ballrom_tim_bcbbla00_tm2, Rom_ballrom_tim_bcbblu00_tm2, Rom_ballrom_tim_bcbgre00_tm2,
    Rom_ballrom_tim_bcbora00_tm2, Rom_ballrom_tim_bcbred00_tm2, Rom_ballrom_tim_bcbwhi00_tm2,
    Rom_ballrom_tim_bcbyel00_tm2, Rom_ballrom_tim_bcbpur00_tm2, Rom_ballrom_tim_bstara00_tm2,
    Rom_ballrom_tim_b_toumei_tm2, Rom_ballrom_tim_braina00_tm2, Rom_ballrom_tim_brainb00_tm2,
    Rom_ballrom_tim_oblock01_tm2, Rom_ballrom_tim_oj_danb_tm2, Rom_ballrom_tim_oj_danr_tm2, -1 };

static int *bubbleRomTbl[] = { bubbleRomTbl0 };

static BubbleAnmDt bubbleAnmDtKikuchiAnim[] = {
    { 0, 0, 32, 32, 300, 0 },
    { 32, 0, 64, 32, 3, 0 },
    { 64, 0, 96, 32, 3, 0 },
    { 0, 32, 32, 64, 3, 0 },
    { 32, 32, 64, 64, 3, 0 },
    { 64, 32, 96, 64, 3, 0 }
};

static BubbleAnmDt nb[] = {
    { 0, 0, 32, 32, 3, 0 },
    { 32, 0, 64, 32, 3, 0 },
    { 64, 0, 96, 32, 3, 0 },
    { 0, 32, 32, 64, 3, 0 },
    { 32, 32, 64, 64, 3, 0 },
    { 64, 32, 96, 64, 3, 0 }
};

static BubbleAnmDt bubbleAnmDtOjamaAnim[] = {
    { 0, 0, 32, 32, 300, 0 },
    { 32, 0, 64, 32, 2, 0 },
    { 64, 0, 96, 32, 2, 0 },
    { 0, 32, 32, 64, 2, 0 },
    { 32, 32, 64, 64, 2, 0 },
    { 64, 32, 96, 64, 2, 0 }
};

static BubbleAnmDt bubbleAnmDtStarAnim[] = {
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 32, 32, 64, 3, 0 },
    { 32, 32, 64, 64, 3, 0 },
    { 64, 32, 96, 64, 3, 0 }
};

static BubbleAnmDt bubbleAnmDtRainbowAnim[] = {
    { 0, 0, 32, 32, 6, Rom_0_tim_braina00_tm2 },
    { 32, 0, 64, 32, 6, Rom_0_tim_braina00_tm2 },
    { 0, 32, 32, 64, 6, Rom_0_tim_braina00_tm2 },
    { 32, 32, 64, 64, 6, Rom_0_tim_braina00_tm2 },
    { 0, 0, 32, 32, 6, Rom_0_tim_braina00_tm2 },
    { 32, 0, 64, 32, 6, Rom_0_tim_braina00_tm2 },
    { 0, 32, 32, 64, 6, Rom_0_tim_braina00_tm2 },
    { 32, 32, 64, 64, 6, Rom_0_tim_braina00_tm2 },
    { 0, 0, 32, 32, 6, Rom_0_tim_braina00_tm2 },
    { 32, 0, 64, 32, 6, Rom_0_tim_braina00_tm2 },
    { 0, 32, 32, 64, 6, Rom_0_tim_braina00_tm2 },
    { 32, 32, 64, 64, 6, Rom_0_tim_braina00_tm2 },
    { 0, 0, 32, 32, 2, Rom_0_tim_brainb00_tm2 },
    { 32, 0, 64, 32, 2, Rom_0_tim_brainb00_tm2 },
    { 64, 0, 96, 32, 2, Rom_0_tim_brainb00_tm2 },
    { 0, 32, 32, 64, 2, Rom_0_tim_brainb00_tm2 },
    { 32, 32, 64, 64, 2, Rom_0_tim_brainb00_tm2 },
    { 64, 32, 96, 64, 2, Rom_0_tim_brainb00_tm2 }
};

static BubbleAnmDt bubbleAnmDtLaserAnim[] = { { 0, 0, 32, 32, 1, 0 } };

static BubbleAnmDt bubbleAnmDtSenbaAnim[] = {
    { 0, 0, 32, 32, 4, 0 },
    { 32, 0, 64, 32, 4, 0 },
    { 64, 0, 96, 32, 4, 0 },
    { 96, 0, 128, 32, 4, 0 },
    { 128, 0, 160, 32, 4, 0 },
    { 160, 0, 192, 32, 4, 0 },
    { 192, 0, 224, 32, 4, 0 },
    { 224, 0, 256, 32, 4, 0 },
    { 0, 32, 32, 64, 4, 0 },
    { 32, 32, 64, 64, 4, 0 },
    { 64, 32, 96, 64, 4, 0 },
    { 96, 32, 128, 64, 4, 0 },
    { 128, 32, 160, 64, 4, 0 },
    { 160, 32, 192, 64, 4, 0 },
    { 192, 32, 224, 64, 4, 0 },
    { 224, 32, 256, 64, 4, 0 },
    { 0, 64, 32, 96, 4, 0 },
    { 32, 64, 64, 96, 4, 0 },
    { 64, 64, 96, 96, 4, 0 },
    { 96, 64, 128, 96, 4, 0 },
    { 128, 64, 160, 96, 4, 0 },
    { 160, 64, 192, 96, 4, 0 },
    { 192, 64, 224, 96, 4, 0 },
    { 224, 64, 256, 96, 4, 0 },
    { 0, 96, 32, 128, 4, 0 },
    { 32, 96, 64, 128, 4, 0 },
    { 64, 96, 96, 128, 4, 0 },
    { 96, 96, 128, 128, 4, 0 },
    { 128, 96, 160, 128, 4, 0 },
    { 160, 96, 192, 128, 4, 0 },
    { 192, 96, 224, 128, 4, 0 },
    { 224, 96, 256, 128, 4, 0 }
};

static BubbleAnmDt bubbleAnmDtKikuchiLAnim[] = { { 0, 0, 96, 86, 1, 0 } };

static BubbleAnmDt bubbleAnmDtKikuchiLAnim2[] = { { 0, 0, 32, 32, 1, 0 } };

static BubbleAnmDt bubbleAnmDtKikuchiLAnim3[] = {
    { 0, 0, 96, 96, 1, 0 },
    { 0, 0, 96, 96, 1, 0 },
    { 0, 0, 96, 96, 1, 0 }
};

static BubbleAnmDt bubbleAnmDtNoAnim[] = { { 0, 0, 32, 32, 1, 0 } };

static BubbleAnmDt bubbleAnmDtNoAnimSI[] = { { 0, 0, 32, 32, 1, 0 } };

static BubbleAnmDt bubbleAnmDtNoAnimTB[] = { { 0, 0, 16, 16, 1, 0 } };

static BubbleAnmDt bubbleAnmDtNoAnimDP[] = { { 16, 16, 48, 48, 1, 0 } };

static const BubbleDetailTbl bubbleDetailTbl[][41] = {
    {
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, Rom_c, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, Rom_0_tim_bdblu000_tm2, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, Rom_0_tim_bdgre000_tm2, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, Rom_0_tim_bdora000_tm2, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, Rom_0_tim_bdred000_tm2, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, Rom_0_tim_bdwhi000_tm2, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, Rom_0_tim_bdyel000_tm2, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, Rom_0_tim_bdpua000_tm2, 32, 32, -1 },
        { 176, 0, bubbleAnmDtNoAnimTB, 1, Rom_0_tim_bcbbla00_tm2, 16, 16, 0 },
        { 176, 0, bubbleAnmDtNoAnimTB, 1, Rom_0_tim_bcbblu00_tm2, 16, 16, 1 },
        { 176, 0, bubbleAnmDtNoAnimTB, 1, Rom_0_tim_bcbgre00_tm2, 16, 16, 2 },
        { 176, 0, bubbleAnmDtNoAnimTB, 1, Rom_0_tim_bcbora00_tm2, 16, 16, 3 },
        { 176, 0, bubbleAnmDtNoAnimTB, 1, Rom_0_tim_bcbred00_tm2, 16, 16, 4 },
        { 176, 0, bubbleAnmDtNoAnimTB, 1, Rom_0_tim_bcbwhi00_tm2, 16, 16, 5 },
        { 176, 0, bubbleAnmDtNoAnimTB, 1, Rom_0_tim_bcbyel00_tm2, 16, 16, 6 },
        { 176, 0, bubbleAnmDtNoAnimTB, 1, Rom_0_tim_bcbpur00_tm2, 16, 16, 7 },
        { 208, 0, bubbleAnmDtKikuchiLAnim3, 3, -1, 96, 86, -1 },
        { 208, 0, bubbleAnmDtKikuchiLAnim3, 3, -1, 96, 86, -1 },
        { 208, 0, bubbleAnmDtKikuchiLAnim3, 3, -1, 96, 86, -1 },
        { 208, 0, bubbleAnmDtKikuchiLAnim3, 3, -1, 96, 86, -1 },
        { 208, 0, bubbleAnmDtKikuchiLAnim3, 3, -1, 96, 86, -1 },
        { 208, 0, bubbleAnmDtKikuchiLAnim3, 3, -1, 96, 86, -1 },
        { 208, 0, bubbleAnmDtKikuchiLAnim3, 3, -1, 96, 86, -1 },
        { 208, 0, bubbleAnmDtKikuchiLAnim3, 3, -1, 96, 86, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, -1, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, -1, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, -1, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, -1, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, -1, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, -1, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, -1, 32, 32, -1 },
        { 208, 0, bubbleAnmDtKikuchiAnim, 6, -1, 32, 32, -1 },
        { 208, 1, bubbleAnmDtStarAnim, 43, Rom_0_tim_bstara00_tm2, 32, 32, -1 },
        { 208, 0, bubbleAnmDtNoAnim, 1, Rom_0_tim_b_toumei_tm2, 32, 32, -1 },
        { 208, 0, bubbleAnmDtRainbowAnim, 18, -1, 32, 32, -1 },
        { 208, 0, bubbleAnmDtLaserAnim, 1, Rom_c_tim_bkant00_tm2, 32, 32, -1 },
        { 0, 0, NULL, 0, Rom_c_tim_bmonoc00_tm2, 0, 0, 0 },
        { 256, 0, bubbleAnmDtNoAnimSI, 1, Rom_c_tim_sblockb0_tm2, 32, 32, -1 },
        { 208, 0, bubbleAnmDtOjamaAnim, 6, Rom_0_tim_oblock01_tm2, 32, 32, -1 }
    }
};

BubbleQualTbl bubbleQualTbl[] = {
    { { 4369 } },
    { { 4369 } },
    { { 4369 } },
    { { 4369 } },
    { { 4369 } },
    { { 4369 } },
    { { 4369 } },
    { { 4369 } },
    { { 4385 } },
    { { 4385 } },
    { { 4385 } },
    { { 4385 } },
    { { 4385 } },
    { { 4385 } },
    { { 4385 } },
    { { 4385 } },
    { { 4401 } },
    { { 4401 } },
    { { 4401 } },
    { { 4401 } },
    { { 4401 } },
    { { 4401 } },
    { { 4401 } },
    { { 4401 } },
    { { 321 } },
    { { 321 } },
    { { 321 } },
    { { 321 } },
    { { 321 } },
    { { 321 } },
    { { 321 } },
    { { 321 } },
    { { 4353 } },
    { { 4353 } },
    { { 4353 } },
    { { 4353 } },
    { { 1114448 } },
    { { 1048832 } },
    { { 1049088 } },
    { { 1114368 } },
    { { 1114368 } },
    { { 0 } },
    { { 0x10000 } },
    { { 0x10000 } },
    { { 0x10000 } }
};

int BECtbl[] = { 15, 16, 17, 18, 19, 20, 21, 22 };

int BEtbl[][2] = {
    { 29, 37 },
    { 30, 38 },
    { 31, 39 },
    { 32, 40 },
    { 34, 42 },
    { 35, 43 },
    { 36, 44 },
    { 33, 41 }
};

int bubbleSetDtQ = 1;

static BigChackUV bigChackUV[] = {
    { 0, 0, 80, 64, 0, 0 },
    { 80, 0, 160, 64, 4, 0 },
    { 0, 64, 80, 128, 4, 0 },
    { 80, 64, 160, 128, 4, 0 },
    { 160, 0, 240, 56, 4, 0 },
    { 160, 56, 240, 112, 4, 0 }
};

static const short laserUVDt[][5] = {
    { 1, 0, 0, 512, 512 },
    { 1, 512, 0, 1024, 512 },
    { 1, 1024, 0, 1536, 512 },
    { 1, 1536, 0, 2048, 512 },
    { 1, 0, 512, 512, 1024 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 1, 512, 512, 1024, 1024 },
    { 1, 1024, 512, 1536, 1024 },
    { 1, 1536, 512, 2048, 1024 },
    { 1, 0, 1024, 512, 1536 },
    { 1, 512, 1024, 1024, 1536 }
};

static const Rbdt rbdt[] = {
    { 0, 0, 256, 216 },
    { 256, 0, 512, 216 },
    { 512, 0, 768, 216 },
    { 768, 0, 1024, 216 },
    { 0, 256, 256, 472 },
    { 256, 256, 512, 472 },
    { 512, 256, 768, 472 }
};

static const Rbdt rrdt[] = {
    { 0, 0, 256, 216 },
    { 256, 0, 512, 216 },
    { 512, 0, 768, 216 },
    { 768, 0, 1024, 216 },
    { 0, 256, 256, 472 },
    { 256, 256, 512, 472 },
    { 512, 256, 768, 472 },
    { 768, 256, 1024, 472 }
};

/*
================
initBubbleWork

Fills the field with the bubbles, blocks and bumpers of a round.
================
*/
void initBubbleWork(BUBBLEWORK *bw, FIELD *field, int type, u_char *mapdata)
{
    int i;
    int x;
    int y;
    int xs;
    int xa;
    int xsize;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    int ysizse;    // unused as well
    BUBBLE *bp;
    u_char *bdt0;
    u_char *bdt;
    u_char *rdt;
    u_char *ddt;
    int dd_q;
    unsigned char *hw;

    bdt0 = calcMapdata_BDT(mapdata);
    rdt = calcMapdata_RDT(mapdata);
    ddt = calcMapdata_DDT(mapdata);

    bw->type = type;
    bw->xnum = field->xnum;
    bw->ynum = field->ynum;
    bw->num = bw->xnum * bw->ynum;
    bw->bubble = ttMalloc(bw->num * 3680);
    bw->field = field;

    if ((gameStatus.mode == FUTARI_DE_TAISEN || gameStatus.mode == CPU_TAISEN) && field->id == 1) {
        if (gameStatus.mode == FUTARI_DE_TAISEN && gameStatus.submode == SM_NORMAL) {
            BUBBLE *bp2;

            for (i = 0, bp = bw->bubble, bp2 = field[-1].bw.bubble; i < bw->num; i++, bp++) {
                cpb(bp, bp2);
                bp2++;
                bp->field = field;
            }
            return;
        } else {
            BUBBLE *bp2 = field[-1].bw.bubble;
            BUBBLE *bp3 = field[-1].bw.bubble;

            bp = bw->bubble;

            for (y = 0; y < bw->ynum; y++) {
                if (!(y & 1)) {
                    for (x = 0; x < bw->xnum - 1; x++) {
                        cpb(bp, &bp2[bw->xnum - 2 - x + bw->xnum * y]);
                        if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x30) {
                            bp->type += 8;
                        }
                        bp->xp = bp3->xp;
                        bp->yp = bp3->yp;
                        bp3++;
                        bp->field = field;
                        bp++;
                    }

                    cpb(bp, &bp2[bw->xnum * y + x]);
                    if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x30) {
                        bp->type += 8;
                    }
                    bp->xp = bp3->xp;
                    bp->yp = bp3->yp;
                    bp3++;
                    bp->field = field;
                    bp++;
                } else {
                    for (x = 0; x < bw->xnum; x++) {
                        cpb(bp, &bp2[bw->xnum - 1 - x + bw->xnum * y]);
                        if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x30) {
                            bp->type += 8;
                        }
                        bp->xp = bp3->xp;
                        bp->yp = bp3->yp;
                        bp3++;
                        bp->field = field;
                        bp++;
                    }
                }
            }

            for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
                for (x = 0; x < bw->xnum; x++, bp++) {
                    if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x40 && x && bp[-1].type == bp->type && y
                            && bp[bw->xnum].type == bp->type && x <= bw->xnum - 2 && bp[1].type == bp->type) {
                        bp->type -= 8;

                        if (!(y & 1)) {
                            bp[-bw->xnum].lmid = bw->xnum;
                            bp[-bw->xnum + 1].lmid = bw->xnum - 1;
                            bp[-1].lmid = 1;
                            bp[1].lmid = -1;
                            bp[bw->xnum].lmid = -bw->xnum;
                            bp[bw->xnum + 1].lmid = -bw->xnum - 1;
                        } else {
                            bp[-bw->xnum - 1].lmid = bw->xnum + 1;
                            bp[-bw->xnum].lmid = bw->xnum;
                            bp[-1].lmid = 1;
                            bp[1].lmid = -1;
                            bp[bw->xnum - 1].lmid = -bw->xnum + 1;
                            bp[bw->xnum].lmid = -bw->xnum;
                        }
                    }
                }
            }
            return;
        }
    }

    switch (field->id) {
    case 0:
        xs = 0;
        xa = 1;
        break;
    case 1:
        xs = bw->xnum - 1;
        xa = -1;
        break;
    }
    for (y = 0, bp = bw->bubble; y < bw->ynum; y++, bdt0 = &bdt0[bw->xnum]) {
        bdt = &bdt0[!((y & 1) || field->id)];

        for (i = 0, x = xs; i < bw->xnum; i++, x += xa, bdt++) {
            int xpos;
            int ypos;

            bp = &bw->bubble[bw->xnum * y + x];

            xpos = x * 512 + 256;
            if (!(y & 1)) {
                xpos += 256;
            }
            ypos = (y - 1) * 432 + 256;

            if (gameStatus.mode == FUTARI_DE_TAISEN && gameStatus.submode == SM_NORMAL) {
                if (y > 0 && y < 5) {
                    bp->type = brand(gameStatus.umode ? gameStatus.isChain == 0 ? 254 : 94 : 222);
                } else {
                    bp->type = BT_NONE;
                }
            } else {
                bp->type = *bdt;
            }
            if (bp->type == BT_RANDOM) {
                bp->type = brand(222);
            }

            if (y == bw->ynum - 1) {
                bp->type = BT_NONE;
            }

            if (!(y & 1) && x == bw->xnum - 1) {
                bp->type = BT_CLOSE;
            }
            initBubble(bp, field, xpos, ypos, bp->type);

            bp->rfg = 0;
        }
    }

    for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
        for (x = 0; x < bw->xnum; x++, bp++) {
            if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x40 && x && bp[-1].type == bp->type && y
                    && bp[bw->xnum].type == bp->type && x <= bw->xnum - 2 && bp[1].type == bp->type) {
                bp->type -= 8;

                if (!(y & 1)) {
                    bp[-bw->xnum].lmid = bw->xnum;
                    bp[-bw->xnum + 1].lmid = bw->xnum - 1;
                    bp[-1].lmid = 1;
                    bp[1].lmid = -1;
                    bp[bw->xnum].lmid = -bw->xnum;
                    bp[bw->xnum + 1].lmid = -bw->xnum - 1;
                } else {
                    bp[-bw->xnum - 1].lmid = bw->xnum + 1;
                    bp[-bw->xnum].lmid = bw->xnum;
                    bp[-1].lmid = 1;
                    bp[1].lmid = -1;
                    bp[bw->xnum - 1].lmid = -bw->xnum + 1;
                    bp[bw->xnum].lmid = -bw->xnum;
                }
            }
        }
    }
    {
        int clof;

        for (y = 0, bp = bw->bubble; y < 12; y++, rdt += (bw->xnum + 3) / 4 * 2) {
            clof = (y ^ 1) & 1;

            for (x = 0; x < bw->xnum; x++, bp++) {
                if (bp->type != BT_NONE) {
                    continue;
                }
                bp->reflectBlockType[0] = (rdt[(x * 2 + clof) / 8] >> (7 - ((x * 2 + clof) & 7))) & 1;
                bp->reflectBlockType[1] = (rdt[(x * 2 + clof + 1) / 8] >> (7 - ((x * 2 + clof + 1) & 7))) & 1;
                bp->reflectBlockType[2] = (rdt[(x * 2 + clof) / 8 + (bw->xnum + 3) / 4] >> (7 - ((x * 2 + clof) & 7)))
                        & 1;
                bp->reflectBlockType[3] =
                        (rdt[(x * 2 + clof + 1) / 8 + (bw->xnum + 3) / 4] >> (7 - ((x * 2 + clof + 1) & 7))) & 1;

                if (*(int *) bp->reflectBlockType == 0) {
                    continue;
                }
                for (i = 0; i < 4; i++) {
                    if (bp->reflectBlockType[i]) {
                        bp->reflectBlockType[i] = (((short) (krand() & 0x7FFF) * 17) >> 15) + 1;
                        if (bp->reflectBlockType[i] >= 8U) {
                            bp->reflectBlockType[i] = 1;
                        }
                    }
                    bp->reflectClock[i] = -1;
                }

                bp->type = BT_REFLECT;
            }
        }
    }

    dd_q = *ddt++;

    for (i = 0; i < dd_q; i++, ddt += 3) {
        bp = &bw->bubble[*ddt + bw->xnum * ddt[1] - !(ddt[1] & 1)];
        bp->type = ddt[2];
        bp->reflectClock[0] = -1;
    }

    for (i = 0, hw = field->HFwork; i < 442; i++) {
        *hw++ = 0;
    }
    if (gameStatus.htype != -1) {
        HFwall *dt;

        for (hw = field->HFwork, dt = HFwallDt[gameStatus.htype]; dt->y != -1; dt++) {
            unsigned char *hw0;

            for (i = 0, hw0 = hw + dt->y * bw->xnum * 2 + dt->x0; i < dt->x1 - dt->x0 + 1; i++) {
                *hw0++ = 1;
            }
        }
    }
}

/*
================
freeBubbleWork
================
*/
void freeBubbleWork(BUBBLEWORK *bw)
{
    ttFree(bw->bubble);
}

/*
================
goBubbleWork

One frame of the bubbles that hang.
================
*/
void goBubbleWork(BUBBLEWORK *bw)
{
    int i;
    int xofsq;
    int yofsq;
    int deg;
    int tdeg;
    int bsize;
    BUBBLE *bp;
    long padr;

    padr = (unsigned int) (inkeyP[0]->repeat | inkeyP[0]->just);

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        switch (bp->stat) {
        case BS_2BUBBLE:
            if (bp->zr[0] != 0x100000) {
                bp->zr[0] += 0x20000;
                bp->zr[1] += 0x20000;
                if (bp->zr[0] > 0x100000) {
                    bp->zr[0] = 0x100000;
                }
            }
            bsize = (bp->zr[0] * 32) >> 20;

            deg = (int) (atan2f(bp->yp + bp->yofs - bp->typ, bp->xp + bp->xofs - bp->txp) * 524288.0f / 3.1415927f);
            tdeg = (int) (atan2f(bp->yp - bp->typ, bp->xp - bp->txp) * 524288.0f / 3.1415927f);
            deg = (deg - tdeg) << 12 >> 12;
            deg = tdeg + deg * 2304 / 4096;
            if (tdeg + 4096 <= deg || deg <= tdeg - 4096) {
                bp->xofs =
                        bp->txp + (int) (bsize * 16.0f
                        * cosf(ANG2RAD(deg))) - bp->xp;
                bp->yofs =
                        bp->typ + (int) (bsize * 16.0f
                        * sinf(ANG2RAD(deg))) - bp->yp;
            } else {
                bp->xofs = bp->yofs = 0;
            }

            if (deg == tdeg && bp->zr[0] == 0x100000) {
                bp->stat = BS_NONE;
                bw->field->chainCheckLeftTime = 2;
            }
            break;
        case BS_2WALL:
            if (bp->zr[0] != 0x100000) {
                bp->zr[0] += 0x20000;
                bp->zr[1] += 0x20000;
                if (bp->zr[0] > 0x100000) {
                    bp->zr[0] = 0x100000;
                }
            }
            xofsq = bp->xofs;
            bp->xofs = bp->xofs * 2304 / 4096;
            if (bp->xofs == xofsq) {
                bp->xofs = 0;
            }
            yofsq = bp->yofs;
            bp->yofs = bp->yofs * 2304 / 4096;
            if (bp->yofs == yofsq) {
                bp->yofs = 0;
            }
            if (bp->xofs == 0 && bp->yofs == 0 && bp->zr[0] == 0x100000) {
                bp->stat = BS_NONE;
                bw->field->chainCheckLeftTime = 2;
            }
            break;
        case BS_NONE:
            if (bp->type == BT_LASER) {
                bp->type = BT_NONE;
                bw->field->chainEndFg0 = 1;

                checkBubbleSolid(bw->field, bw);
            }
            break;
        }
    }
}

/*
================
dispBubbleWork
================
*/
void dispBubbleWork(BUBBLEWORK *bw)
{
    int x;
    int y;
    BUBBLE *bp;
    ttKSPRITE *spr;
    BubbleDetailTbl *btbl;
    int base_x;
    int base_y;
    int prims;
    int prio_FIELDBUBBLE;
    int prio_FIELDBUBBLE_COVER;
    int prio_BIGBUBBLE;
    int prio_FIELDBUBBLE_MASK;
    int prio_FIELDBUBBLE_PRE;

    btbl = bubbleDetailTbl[gameStatus.ballSet];
    base_x = bw->field->baseXp;
    base_y = bw->field->baseYp;

    if (gameStatus.lineOverFg == 0) {
        prio_FIELDBUBBLE = PRIO_FIELDBUBBLE;
        prio_FIELDBUBBLE_COVER = PRIO_FIELDBUBBLE_COVER;
        prio_BIGBUBBLE = PRIO_BIGBUBBLE;
        prio_FIELDBUBBLE_MASK = PRIO_FIELDBUBBLE_MASK;
        prio_FIELDBUBBLE_PRE = PRIO_FIELDBUBBLE_PRE;
    } else {
        prio_FIELDBUBBLE = PRIO_FIELDBUBBLE2;
        prio_FIELDBUBBLE_COVER = PRIO_FIELDBUBBLE_COVER2;
        prio_BIGBUBBLE = PRIO_BIGBUBBLE2;
        prio_FIELDBUBBLE_MASK = PRIO_FIELDBUBBLE_MASK2;
        prio_FIELDBUBBLE_PRE = PRIO_FIELDBUBBLE_PRE2;
    }

    setFieldShadeMask(shadeOTP, shadeOTZP, prio_FIELDBUBBLE_MASK, prio_FIELDBUBBLE_PRE, 1);

    for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
        for (x = 0; x < bw->xnum; x++, bp++) {
            int xpos;
            int ypos;
            int sox;

            if (gameStatus.mode && y == 0) {
                continue;
            }
            if (!(bp->type != BT_NONE && bp->type != BT_CLOSE)) {
                continue;
            }
            if (bp->type >= BT_EBLACK && bp->type < BT_STAR) {
                continue;
            }

            if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x30) {
                dispOneBigBubble(bp, bw->field, bp->xp, bp->yp, prio_BIGBUBBLE);
            } else if (bp->type == BT_REFLECT) {
                dispOneReflectBlock(bp, bw->field, bp->xp, bp->yp, prio_FIELDBUBBLE);
            } else if (bp->type == BT_DPR || bp->type == BT_DPL) {
                dispOneDumper(bp, bw->field, bp->xp, bp->yp, prio_FIELDBUBBLE);
            } else {
                spr = bp->spr;

                spr->prim = 0;

                spr->xSize = (btbl[bp->type].dispXSize * bp->zr[0]) >> 16;
                spr->ySize = (btbl[bp->type].dispYSize * bp->zr[1]) >> 16;

                if (bp->leftAnmCnt == -2) {
                    bp->dataCtr = 0;
                    bp->leftAnmCnt = btbl[bp->type].dt[bp->dataCtr].dispCount;
                }

                if (bp->leftAnmCnt <= 0) {
                    if (bp->grayfg == 0) {
                        bp->dataCtr++;
                    }
                    if (bp->dataCtr >= btbl[bp->type].maxAnmCnt) {
                        bp->dataCtr = 0;
                    }
                    bp->leftAnmCnt = btbl[bp->type].dt[bp->dataCtr].dispCount - 1;
                } else if (bp->grayfg == 0) {
                    bp->leftAnmCnt--;
                }
                spr->u0 = btbl[bp->type].dt[bp->dataCtr].u1 << 4;
                spr->v0 = btbl[bp->type].dt[bp->dataCtr].v1 << 4;
                spr->u1 = btbl[bp->type].dt[bp->dataCtr].u2 << 4;
                spr->v1 = btbl[bp->type].dt[bp->dataCtr].v2 << 4;

                if (btbl[bp->type].rom >= 0) {
                    ttMakeTIM2Env(ballRc[btbl[bp->type].rom].w, bp->env);
                } else {
                    ttMakeTIM2Env(ballRc[btbl[bp->type].dt[bp->dataCtr].rom].w, bp->env);
                }

                if ((bubbleQualTbl[bp->type].flag[0] & 0xF000) && bp->grayfg) {
                    bp->env[0].info.tex01e0.CBP = ballRc->param[1];
                    sox = 0;
                } else {
                    sox = bw->field->sox;
                }

                xpos = bp->xp + bp->xofs + base_x + sox;
                ypos = bp->yp + bp->yofs + base_y;

                prims = setDefaultEnv(shadeOTP);
                if (y == 0) {
                    prims += setScissor(shadeOTP, bw->field->scissor, 0, 20, 639, 223);
                }

                prims += ttPutKSprite(shadeOTP, spr, xpos - spr->xSize / 2,
                        ypos - spr->ySize / 2, prio_FIELDBUBBLE, bp->env);
                ttAdd2OTZ(shadeOTZP, prio_FIELDBUBBLE, prims);

                if (bp->type == BT_SITEN) {
                    dispSitenMouth(bp, bw->field, xpos, ypos, prio_FIELDBUBBLE_COVER);
                }
            }
        }
    }
}

/*
================
initBubble
================
*/
void initBubble(BUBBLE *bp, FIELD *field, int xp, int yp, int type)
{
    BubbleDetailTbl *btbl = bubbleDetailTbl[gameStatus.ballSet];

    bp->type = type;
    bp->stat = BS_NONE;
    bp->field = field;
    bp->xp = xp;
    bp->yp = yp;
    bp->xofs = bp->yofs = 0;
    bp->hr = btbl[bp->type].hr;
    bp->zr[0] = bp->zr[1] = 0x100000;
    bp->grayfg = 0;
    bp->bigPoyoTrig = bp->bigPoyoing = 0;
    bp->bigChacking = 0;
    bp->bigChackClock = ((krand() & 0x7FFF) * 90) >> 15;
    bp->bigChackR = 0;
    bp->laserClock = 0;
    bp->randomClock = krand();

    if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x10 || bp->type == BT_OJAMA) {
        bp->dataCtr = 0;
        bp->leftAnmCnt = (krand() * 300) >> 15;
    } else {
        bp->leftAnmCnt = -2;
    }
}

/*
================
initMBubbleWork
================
*/
void initMBubbleWork(MBUBBLEWORK *mbw, FIELD *field)
{
    int i;
    MBUBBLE *mb;

    for (i = 0, mb = mbw->mbubble; i < 128; i++, mb++) {
        initMBubble(mb);
    }
    mbw->field = field;
}

/*
================
initMBubble
================
*/
void initMBubble(MBUBBLE *mb)
{
    mb->stat = MBS_NONE;
    mb->speed = 160;
}

/*
================
goMBubbleWork

One frame of the bubbles that move: shots, falling ones, and those of an attack.
================
*/
void goMBubbleWork(MBUBBLEWORK *mbw)
{
    int i;
    int cnt;
    MBUBBLE *mb;

    for (i = 0, mb = mbw->mbubble; i < 128; i++, mb++) {
        switch (mb->stat) {
        case MBS_NONE:
            break;
        case MBS_FALL:
            if (mb->fallWaitFg) {
                break;
            }
            if (mb->gap) {
                mb->gap--;
                break;
            }
            if ((mb->ys += 10) >= 384) {
                mb->ys = 384;
            }
            mb->yp += mb->ys;
            if (mb->yp >= 9216) {
                mb->stat = MBS_NONE;
                break;
            }

            break;
        case MBS_EXPL:
            if ((mb->ys += 10) >= 768) {
                mb->ys = 768;
            }
            mb->yp += mb->ys;
            if (mb->yp >= 9216) {
                mb->stat = MBS_NONE;
                break;
            }

            break;
        case MBS_GO:
            if (mb->yp >= 6912) {
                mb->stat = MBS_NONE;
                mb->field->chainEndFg0 = 1;

                if (mb->bubble.type == BT_LASER) {
                    checkBubbleSolid(mbw->field, &mbw->field->bw);
                }
                break;
            }

            if ((gameStatus.ismall == 0 && mb->clock == 6) || (gameStatus.ismall == 1 && mb->clock == 4)) {
                int effType;
                sXY sxy;

                sxy.x = (mbw->field->baseXp + mb->xp) >> 4;
                sxy.y = (mbw->field->baseYp + mb->yp) >> 4;
                effType = (mb->deg & 0xFFFFF) >= 0xA0000 ? (mb->deg & 0xFFFFF) > 0xE0000 ? 49 : 48 : 47;
                startEffect(effType, &sxy);
            }
            mb->xq = mb->xp;
            mb->yq = mb->yp;
            mb->xp += (int) (mb->speed * cosf(ANG2RAD(mb->deg)));
            mb->yp += (int) (mb->speed * sinf(ANG2RAD(mb->deg)));

            mb->clock++;
            break;
        case MBS_ATTACK:
            mb->yp -= 216;

            if (mb->yp <= ((mb->y - 1) * 27 + 16) << 4) {
                sXY sxy;
                BUBBLE *bp;

                bp = &mbw->field->bw.bubble[mb->x + mbw->field->bw.xnum * mb->y];

                if (mb->bubble.type == BT_OJAMA && mb->y >= 12) {
                    mb->bubble.xp = mb->xp;
                    mb->bubble.yp = mb->yp;
                    mb->bubble.zr[0] = mb->bubble.zr[1] = 0x100000;
                    newTearMBubble0(bp->field, mb, &mb->bubble);
                } else {
                    mb->stat = MBS_NONE;
                    initBubble(bp, bp->field, bp->xp, bp->yp, mb->bubble.type);
                    sxy.x = (bp->xp + bp->field->baseXp) >> 4;
                    sxy.y = (bp->yp + bp->field->baseYp) >> 4;
                    startBright(65, &sxy, field);
                }
                mbw->field->attackNum--;
                break;
            }
            cnt = (mb->yp + 176) % 864;
            if (cnt >= 432) {
                cnt = 864 - cnt;
            }
            cnt = -(cnt * 256) / 432 + 128;
            if (mb->field->dlevel & 1) {
                cnt = -cnt;
            }
            mb->xp = ((mb->x * 32 + 24) << 4) + cnt;
            break;
        case MBS_CHAIN:
            if ((mb->ys += 10) >= 384) {
                mb->ys = 384;
            }
            mb->y += mb->ys;

            if (mb->clock < 10) {
                mb->xp = mb->x;
                mb->yp = mb->y;
            } else {
                int clk = mb->clock - 10;
                BUBBLE *cbp = &mbw->field->bw.bubble[mb->chainID];

                if (clk == 48) {
                    mb->stat = MBS_NONE;
                    initBubble(cbp, cbp->field, cbp->xp, cbp->yp, mb->bubble.type);
                    cbp->rfg = 1;
                    mbw->field->crnum--;
                    break;
                }

                mb->xp = mb->bubble.xp =
                        (int) (cosf(clk * 3.1415927f / 48.0f) * ((mb->x - cbp->xp) / 2) + (mb->x + cbp->xp) / 2);
                mb->yp = mb->bubble.yp = mb->y + (cbp->yp - mb->y) * clk / 48;

                newMirageMBubble(mbw->field, &mb->bubble);
            }

            mb->clock++;
            break;
        case MBS_RERASE:
            if (mb->clock + 1 >= 32) {
                mb->stat = MBS_NONE;
                break;
            }
            mb->clock++;
            break;
        case MBS_CDEATH:
            if (mb->clock > 96) {
                mb->stat = MBS_NONE;
                break;
            }
            mb->clock++;
            break;
        case MBS_MIRAGE:
            if (mb->clock > 8) {
                mb->stat = MBS_NONE;
            } else {
                mb->clock++;
                break;
            }
        }
    }
}

/*
================
disposeActiveMBubble

Takes all moving bubbles away.
================
*/
void disposeActiveMBubble(MBUBBLEWORK *mbw)
{
    int i;
    MBUBBLE *mb;

    for (i = 0, mb = mbw->mbubble; i < 128; i++, mb++) {
        if (mb->stat == MBS_GO) {
            mb->stat = MBS_NONE;
        }
    }
}

/*
================
dispMBubbleWork
================
*/
void dispMBubbleWork(MBUBBLEWORK *mbw)
{
    int i;
    int fr;
    MBUBBLE *mb;

    for (i = 0, mb = mbw->mbubble; i < 128; i++, mb++) {
        switch (mb->stat) {
        case MBS_NONE:
            break;
        case MBS_GO:
        case MBS_FALL:
        case MBS_EXPL:
        case MBS_ATTACK:
        case MBS_CHAIN:
            if ((bubbleQualTbl[mb->bubble.type].flag[0] & 0xF0) != 0x30) {
                if (mb->bubble.type == BT_REFLECT) {
                    dispOneReflectBlock(&mb->bubble, mb->field, mb->xp, mb->yp, PRIO_MBUBBLE);
                } else if (mb->bubble.type == BT_DPR || mb->bubble.type == BT_DPL) {
                    dispOneDumper(&mb->bubble, mb->field, mb->xp, mb->yp, PRIO_MBUBBLE);
                } else if (mb->bubble.type == BT_SITEN) {
                    dispSitenMouth(&mb->bubble, mb->field, mb->xp, mb->yp, 100);
                } else if (mb->bubble.type == BT_LASER) {
                    dispOneBubbleWithLaser(&mb->bubble, mb->field, mb->xp, mb->yp, PRIO_MBUBBLE, mb->deg + 0x40000,
                            100);
                } else {
                    dispOneBubble(&mb->bubble, mb->field, mb->xp, mb->yp, PRIO_MBUBBLE);
                }

                if (mb->stat == MBS_ATTACK) {
                    dispAttackEffect(&mb->bubble, mb->field, mb->xp, mb->yp, PRIO_MBUBBLE);
                }
            } else {
                dispOneBigBubble(&mb->bubble, mb->field, mb->xp, mb->yp, PRIO_MBUBBLE);
            }
            break;
        case MBS_RERASE:
            mb->bubble.zr[0] = mb->bubble.zr[1] = (32 - mb->clock) * 0x8000;
            fr = mb->clock >= 16 ? 128 - (mb->clock - 16) * 8 : 128;
            dispOneBubble0(&mb->bubble, mb->field, mb->xp, mb->yp, PRIO_MBUBBLE, shadeOTP, fr, 0);
            {
                int prims;
                int r;
                ttKRSPRITE *spr;
                ttTIM2_ENV *env;

                spr = mb->bubble.rspr;
                env = &mb->bubble.env[2];

                r = -(mb->clock * 0x80000) / 32;

                spr->xSize = 512;
                spr->ySize = 512;
                spr->prim = 0;
                spr->alpha = fr;
                spr->u0 = 0;
                spr->v0 = 0;
                spr->u1 = 512;
                spr->v1 = 512;

                ttMakeTIM2Env(ballRc[Rom_c_tim_sblockb1_tm2].w, env);
                env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

                prims = setDefaultEnv(shadeOTP);
                prims += setPluralClut(shadeOTP, plural, env->info.tex01.CBP, env->info.tex01.CBP,
                        ((mb->bubble.randomClock + frame) >> 1) % 14 + 1);
                plural++;
                activePlural[frame & 1]++;
                prims += ttPutKRSprite(shadeOTP, spr, mb->field->baseXp + mb->xp, mb->field->baseYp + mb->yp,
                        PRIO_MBUBBLE_WINDMILL, r, 256, 256, env);
                ttAdd2OTZ(shadeOTZP, PRIO_MBUBBLE_WINDMILL, prims);
                break;
            }
        case MBS_CDEATH:
            {
                int id;
                int prims;
                int r;
                ttKSPRITE *spr;
                ttTIM2_ENV *env;

                spr = mb->bubble.spr;
                env = mb->bubble.env;

                if (mb->clock >= 64) {
                    break;
                }
                r = mb->clock * 0x8000;
                mb->xp += (int) (cosf(ANG2RAD(r)) * 32.0f);
                mb->yp += 8;

                id = mb->clock % 48 / 12;

                spr->xSize = 1280;
                spr->ySize = 1024;
                spr->prim = 0;
                spr->alpha = mb->clock >= 32 ? 64 - (mb->clock - 32) * 2 : 64;
                spr->u0 = bigChackUV[id].u0 << 4;
                spr->v0 = bigChackUV[id].v0 << 4;
                spr->u1 = bigChackUV[id].u1 << 4;
                spr->v1 = bigChackUV[id].v1 << 4;

                ttMakeTIM2Env(ballRc[Rom_c_tim_bdekab00_tm2].w, env);
                env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

                prims = setDefaultEnv(shadeOTP);
                prims += setPluralClut(shadeOTP, plural, env->info.tex01.CBP, env->info.tex01.CBP, 9);
                plural++;
                activePlural[frame & 1]++;

                prims += ttPutKSprite2(shadeOTP, spr, mb->field->baseXp + mb->xp - spr->xSize / 2,
                        mb->field->baseYp + mb->yp + bigChackUV[id].yo - spr->ySize / 2, PRIO_CDEATH, env,
                        mb->bubble.bigChackID != 0);
                ttAdd2OTZ(shadeOTZP, PRIO_CDEATH, prims);

                spr++;
                env++;

                ttMakeTIM2Env(ballRc[Rom_c_tim_bdekab01_tm2].w, env);
                env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

                spr->xSize = 1024;
                spr->ySize = 640;
                spr->prim = 0;
                spr->alpha = (spr - 1)->alpha;
                spr->u0 = spr->v0 = 0;
                spr->u1 = spr->xSize;
                spr->v1 = spr->ySize;

                prims = ttPutKSprite(shadeOTP, spr, mb->field->baseXp + mb->xp - spr->xSize / 2,
                        mb->field->baseYp + mb->yp + bigChackUV[id].yo - 512 - spr->ySize / 2, PRIO_CDEATH, env);
                ttAdd2OTZ(shadeOTZP, PRIO_CDEATH, prims);
            }
            break;
        case MBS_MIRAGE:
            {
                int alpha;

                alpha = 128 - mb->clock * 128 / 10;
                dispOneBubble0(&mb->bubble, mb->field, mb->xp, mb->yp, 98 - mb->clock, shadeOTP, alpha, 98 - mb->clock);
            } break;
        }
    }
}

/*
================
checkBubbleWork
================
*/
void checkBubbleWork(FIELD *field, MBUBBLEWORK *mbw, BUBBLEWORK *bw)
{
    int i;
    MBUBBLE *mb;

    for (i = 0, mb = mbw->mbubble; i < 128; i++, mb++) {
        if (mb->stat == MBS_GO) {
            checkBubbleWork0(field, mb, bw, 0);
        }
    }
}

/*
================
checkBubbleWork0

What does mb hit next, a wall or a bubble? fg: only asks, for the line that shows the way of a shot. Returns NULL
for nothing.
================
*/
HITINFO *checkBubbleWork0(FIELD *field, MBUBBLE *mb, BUBBLEWORK *bw, unsigned int fg)
{
    int lpq;
    int qhq;
    BubbleDetailTbl *btbl = bubbleDetailTbl[gameStatus.ballSet];
    int redo = 0;
    HITINFO hitinfoSave;
    HITINFO *rh;

    rh = NULL;
    lpq = 0;
    qhq = 0;

    while (1) {
        int hq;
        int hn;
        int degq;
        int xp;
        int yp;
        int xq;
        int yq;

        hq = 0;

        if (mb->xp == mb->xq && mb->yp == mb->yq) {
            break;
        }

        checkBubbleToSolid(mb, &field->sw, &hitinfo[hq], &hq, fg & 1 ? 1 : 0);
        checkBubbleToBubble(mb, &field->bw, &hitinfo[hq], &hq);

        if (hq == 0) {
            if (redo) {
                if (qhq >= 2) {
                    mb->xp = hitinfoSave.hx;
                    mb->yp = hitinfoSave.hy;
                } else {
                    mb->xp = hitinfoSave.nx;
                    mb->yp = hitinfoSave.ny;
                }

                if (hitinfoSave.type == HT_BOUND && !(fg & 1) && hitinfoSave.sid != -1
                        && field->sw.solid[hitinfoSave.sid].fid != -1) {
                    BUBBLE *bp = &mb->field->bw.bubble[field->sw.solid[hitinfoSave.sid].bid];

                    if (bp->type == BT_DPR) {
                        setPlBaseMove(&pl[field->sw.solid[hitinfoSave.sid].fid], 1);
                    }
                    if (bp->type == BT_DPL) {
                        setPlBaseMove(&pl[field->sw.solid[hitinfoSave.sid].fid], -1);
                    }
                }
            }
            break;
        }

        qhq = hq;
        hn = hq;
        checkBubbleFirst(mb, hitinfo, &hq);

        if (mb->bubble.type == BT_LASER) {
            int broken = 0;

            while (1) {
                int id = hitinfo[hq].xcnt + field->xnum * hitinfo[hq].ycnt;
                BUBBLE *bp = &bw->bubble[id];

                if (hitinfo[hq].type == HT_STICK_BUBBLE && !(bubbleQualTbl[bp->type].flag[0] & 0xF00000)) {
                    hn--;
                    broken++;
                    if (!(fg & 1)) {
                        sXY sxy;

                        if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x40) {
                            int lpc;
                            int mid;

                            mid = id + bp->lmid;

                            for (lpc = 0; lpc < field->xnum * field->ynum; lpc++) {
                                if ((bubbleQualTbl[bw->bubble[lpc].type].flag[0] & 0xF0) == 0x40
                                        && bw->bubble[lpc].lmid + lpc == mid) {
                                    bw->bubble[lpc].type = BT_NONE;
                                    sxy.x = (field->baseXp + bw->bubble[lpc].xp) >> 4;
                                    sxy.y = (field->baseYp + bw->bubble[lpc].yp) >> 4;
                                    startEffect(64, &sxy);
                                }

                                if ((bubbleQualTbl[bw->bubble[lpc].type].flag[0] & 0xF0) == 0x30 && lpc == mid) {
                                    bw->bubble[lpc].type = BT_NONE;
                                    sxy.x = (field->baseXp + bw->bubble[lpc].xp) >> 4;
                                    sxy.y = (field->baseYp + bw->bubble[lpc].yp) >> 4;
                                    startEffect(64, &sxy);
                                }
                            }
                        } else {
                            sxy.x = (field->baseXp + bp->xp) >> 4;
                            sxy.y = (field->baseYp + bp->yp) >> 4;
                            startEffect(64, &sxy);
                            bp->type = BT_NONE;
                        }
                    }

                    if (hn == 0) {
                        break;
                    }
                    if (hq != hn) {
                        hitinfo[hq] = hitinfo[hn];
                    }
                } else {
                    break;
                }

                hq = hn;
                checkBubbleFirst(mb, hitinfo, &hq);
            }

            if (hn == 0) {
                break;
            }
        }
        xp = mb->xp;
        yp = mb->yp;
        xq = mb->xq;
        yq = mb->yq;
        mb->xp = hitinfo[hq].nx;
        mb->yp = hitinfo[hq].ny;
        mb->xq = hitinfo[hq].hx;
        mb->yq = hitinfo[hq].hy;
        degq = mb->deg;
        mb->deg = hitinfo[hq].deg;
        if (hitinfo[hq].type == HT_BOUND) {
            mb->speed = hitinfo[hq].speed;
        }

        if (fg & 2) {
            if (field->ghlid < 254) {
                field->ghlpos[field->ghlid][0] = field->baseXp + xq;
                field->ghlpos[field->ghlid][1] = field->baseYp + yq;
                field->ghlpos[field->ghlid + 1][0] = field->baseXp + mb->xq;
                field->ghlpos[field->ghlid + 1][1] = field->baseYp + mb->yq;
                field->ghlcnt[field->ghlid + 1][0] = -1;
                field->ghlid++;
            }
        }

        if (!(fg & 1)) {
            switch (hitinfo[hq].type) {
            case HT_BOUND:
                switch (hitinfo[hq].walltype) {
                case SWT_R:
                case SWT_L:
                case SWT_D:
                case SWT_U:
                    SE_ON(gameStatus.ismall && (bubbleQualTbl[mb->bubble.type].flag[0] & 0xF0) == 0x20
                            ? SE_SBUBBLE_REFLECT : SE_BUBBLE_REFLECT_WALL);
                    break;
                case SWT_RM:
                case SWT_LM:
                case SWT_DM:
                case SWT_UM:
                    SE_ON(SE_CONVEYOR_REFLECT);
                    break;
                }
                break;
            case HT_STICK_WALL:
                switch (hitinfo[hq].walltype) {
                case SWT_D:
                case SWT_U:
                case SWT_DM:
                case SWT_UM:
                    SE_ON(SE_BUBBLE_REFLECT_CEILING);
                    break;
                case SWT_DS:
                case SWT_US:
                    SE_ON(SE_TOUCH_BUBBLE_CEILING);
                    break;
                case SWT_R:
                case SWT_L:
                case SWT_RM:
                case SWT_LM:
                    SE_ON(SE_BUBBLE_REFLECT_WALL);
                    break;
                }
                break;
            case HT_STICK_BUBBLE:
                if (bw->bubble[hitinfo[hq].xcnt + bw->xnum * hitinfo[hq].ycnt].type == BT_SITEN) {
                    SE_ON(SE_TOUCH_BUBBLE_CEILING);
                } else {
                    SE_ON(SE_TOUCH_BUBBLE_BUBBLE);
                }
                break;
            }
        }
        if (hitinfo[hq].type == HT_STICK_WALL || hitinfo[hq].type == HT_STICK_BUBBLE) {
            int x;
            int y;
            BUBBLE *bp;

            if (hitinfo[hq].type == HT_STICK_WALL) {
                bp = findNearEmptyBubble(field, bw, mb->xq, mb->yq, &x, &y);
            } else {
                bp = findNearEmptyBubble2(field, bw, mb->xq, mb->yq, hitinfo[hq].xcnt, hitinfo[hq].ycnt, &x, &y);
            }
            hitinfo[hq].tox = x;
            hitinfo[hq].toy = y;

            if (!(fg & 1)) {
                {
                    int ix;
                    int iy;
                    int xofs;
                    int yofs;
                    sXY sxy;

                    xofs = mb->xq - bp->xp;
                    yofs = mb->yq - bp->yp;
                    ix = bp->xp;
                    iy = bp->yp;
                    *bp = mb->bubble;
                    bp->xp = ix;
                    bp->yp = iy;
                    bp->xofs = xofs;
                    bp->yofs = yofs;
                    bp->stat = hitinfo[hq].type == HT_STICK_WALL ? BS_2WALL : BS_2BUBBLE;
                    bp->txp = hitinfo[hq].tx;
                    bp->typ = hitinfo[hq].ty;
                    sxy.x = (bp->xp + field->baseXp) >> 4;
                    sxy.y = (bp->yp + field->baseYp) >> 4;
                    startBright(45, &sxy, field);
                }

                if (btbl[bp->type].expandType >= 0) {
                    bp->type = btbl[bp->type].expandType;
                    if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x10 || bp->type == BT_OJAMA) {
                        bp->dataCtr = 0;
                        bp->leftAnmCnt = (krand() * 300) >> 15;
                    } else {
                        bp->leftAnmCnt = -2;
                    }
                    bp->hr = btbl[bp->type].hr;
                    bp->zr[0] = bp->zr[1] = 0x80000;
                }

                mb->stat = MBS_NONE;
                field->chainX = x;
                field->chainY = y;
                field->targetX = hitinfo[hq].xcnt;
                field->targetY = hitinfo[hq].ycnt;

                if (hitinfo[hq].type == HT_STICK_BUBBLE) {
                    BUBBLE *bt;

                    bt = &bw->bubble[field->targetX + bw->xnum * field->targetY];
                    if ((bubbleQualTbl[bt->type].flag[0] & 0xF0) == 0x40) {
                        bt = &bt[bt->lmid];
                        bt->bigPoyoTrig = 1;

                        bt->bigPoyoDeg = (int) (atan2f(bt->yp - yp, bt->xp - xp) * 524288.0f / 3.1415927f);
                    }
                }
            }

            rh = &hitinfo[hq];
            break;
        } else {
            redo = 1;
            hitinfoSave = hitinfo[hq];
        }

        lpq++;
    }

    if (fg & 2) {
        if (field->ghlid < 254) {
            field->ghlpos[field->ghlid][0] = field->baseXp + mb->xq;
            field->ghlpos[field->ghlid][1] = field->baseYp + mb->yq;
            field->ghlpos[field->ghlid + 1][0] = field->baseXp + mb->xp;
            field->ghlpos[field->ghlid + 1][1] = field->baseYp + mb->yp;
            field->ghlMCount += 4096;
            field->ghlcnt[field->ghlid + 1][0] = field->ghlMCount;
            field->ghlid++;
        }
    }

    return rh;
}

/*
================
checkBubbleToSolid

Adds the hits with walls and blocks to hi.
================
*/
void checkBubbleToSolid(MBUBBLE *mb, SOLIDWORK *sw, HITINFO *hi, int *hq, int noef)
{
    int i;
    int min;    // unused in the original as well
    int max;    // unused in the original as well
    int hx;
    int hy;
    float zx;
    float zy;
    SOLID *sp;

    for (i = 0, sp = sw->solid; i < sw->count; i++, sp++) {
        switch (sp->type) {
        case SWT_D:
        case SWT_DS:
        case SWT_DM:
            if (!(mb->yp <= mb->yq && mb->yq > sp->lim + mb->bubble.hr && mb->yp <= sp->lim + mb->bubble.hr)) {
                break;
            }
            hx = (int) (mb->xq + (sp->lim + mb->bubble.hr - mb->yq)
                    / tanf(ANG2RAD(mb->deg)));
            if (!(hx >= sp->min - mb->bubble.hr && hx <= sp->max + mb->bubble.hr)) {
                break;
            }
            hi->hx = hx;
            hi->hy = sp->lim + mb->bubble.hr;

            if (sp->type == SWT_DM && WXD) {
                int tmpSpeed;
                int lvec;

                zx = mb->speed * cosf(ANG2RAD(mb->deg))
                        + (gameStatus.rtype != 1 ? -WXD : WXD);
                zy = mb->speed * sinf(ANG2RAD(mb->deg));
                hi->deg = -(int) (atan2f(zy, zx) * 524288.0f / 3.1415927f);
                tmpSpeed = (int) sqrtf(zx * zx + zy * zy);
                hi->speed = MAX(mb->speed, tmpSpeed);
                lvec = (int) sqrtf((hi->hx - mb->xp) * (hi->hx - mb->xp) + (hi->hy - mb->yp) * (hi->hy - mb->yp));
                hi->nx =
                        hi->hx + (int) (lvec * cosf((((hi->deg + 0x80000) & 0xFFFFF) - 0x80000) * 3.1415927f
                        / 524288.0f));
                hi->ny =
                        hi->hy + (int) (lvec * sinf((((hi->deg + 0x80000) & 0xFFFFF) - 0x80000) * 3.1415927f
                        / 524288.0f));
            } else {
                hi->nx = mb->xp;
                hi->ny = hi->hy - (mb->yp - hi->hy);
                hi->deg = -mb->deg;
                hi->speed = mb->speed;
            }
            hi->ny++;
            if (mb->xq > mb->xp) {
                hi->hx++;
                hi->nx++;
            }
            if (mb->xq < mb->xp) {
                hi->hx--;
                hi->nx--;
            }
            hi->type = sp->type == SWT_DS;
            hi->walltype = sp->type;
            hi->xcnt = hi->ycnt = -1;

            if (noef == 0 && sp->fid != -1) {
                BUBBLE *bp = &mb->field->bw.bubble[sp->bid];

                bp->reflectClock[sp->rid] = 0;
                hi->sid = i;
            } else {
                hi->sid = -1;
            }
            hi++;
            (*hq)++;
            break;
        case SWT_R:
        case SWT_RM:
            if (!(mb->xp <= mb->xq && mb->xq > sp->lim + mb->bubble.hr && mb->xp <= sp->lim + mb->bubble.hr)) {
                break;
            }
            hy = (int) (mb->yq + (sp->lim + mb->bubble.hr - mb->xq)
                    / tanf((((-mb->deg + 0x40000) & 0xFFFFF) - 0x80000) * 3.1415927f / 524288.0f));
            if (!(hy >= sp->min - mb->bubble.hr && hy <= sp->max + mb->bubble.hr)) {
                break;
            }
            hi->hy = hy;
            hi->hx = sp->lim + mb->bubble.hr;

            if (sp->type == SWT_RM && WYR) {
                int tmpSpeed;
                int lvec;

                zx = mb->speed * cosf(ANG2RAD(mb->deg));
                zy = mb->speed * sinf(ANG2RAD(mb->deg))
                        - (gameStatus.rtype != 1 ? -WYR : WYR);
                hi->deg = 0x80000 - (int) (atan2f(zy, zx) * 524288.0f / 3.1415927f);
                tmpSpeed = (int) sqrtf(zx * zx + zy * zy);
                hi->speed = MAX(mb->speed, tmpSpeed);
                lvec = (int) sqrtf((hi->hx - mb->xp) * (hi->hx - mb->xp) + (hi->hy - mb->yp) * (hi->hy - mb->yp));
                hi->nx =
                        hi->hx + (int) (lvec * cosf((((hi->deg + 0x80000) & 0xFFFFF) - 0x80000) * 3.1415927f
                        / 524288.0f));
                hi->ny =
                        hi->hy + (int) (lvec * sinf((((hi->deg + 0x80000) & 0xFFFFF) - 0x80000) * 3.1415927f
                        / 524288.0f));
            } else {
                hi->nx = hi->hx - (mb->xp - hi->hx);
                hi->ny = mb->yp;
                hi->deg = 0x80000 - mb->deg;
                hi->speed = mb->speed;
            }
            hi->nx++;
            if (mb->yq > mb->yp) {
                hi->hy++;
                hi->ny++;
            }
            if (mb->yq < mb->yp) {
                hi->hy--;
                hi->ny--;
            }
            hi->type = HT_BOUND;
            hi->walltype = sp->type;
            hi->xcnt = hi->ycnt = -1;

            if (noef == 0 && sp->fid != -1) {
                BUBBLE *bp = &mb->field->bw.bubble[sp->bid];

                bp->reflectClock[sp->rid] = 0;
                hi->sid = i;
            } else {
                hi->sid = -1;
            }
            hi++;
            (*hq)++;
            break;
        case SWT_U:
        case SWT_US:
        case SWT_UM:
            if (!(mb->yp >= mb->yq && mb->yq < sp->lim - mb->bubble.hr && mb->yp >= sp->lim - mb->bubble.hr)) {
                break;
            }
            hx = (int) (mb->xq + (sp->lim - mb->bubble.hr - mb->yq)
                    / tanf(ANG2RAD(mb->deg)));
            if (!(hx >= sp->min - mb->bubble.hr && hx <= sp->max + mb->bubble.hr)) {
                break;
            }
            hi->hx = hx;
            hi->hy = sp->lim - mb->bubble.hr;

            if (sp->type == SWT_UM && WXU) {
                int tmpSpeed;
                int lvec;

                zx = mb->speed * cosf(ANG2RAD(mb->deg))
                        - (gameStatus.rtype != 1 ? -WXU : WXU);
                zy = mb->speed * sinf(ANG2RAD(mb->deg));
                hi->deg = -(int) (atan2f(zy, zx) * 524288.0f / 3.1415927f);
                tmpSpeed = (int) sqrtf(zx * zx + zy * zy);
                hi->speed = MAX(mb->speed, tmpSpeed);
                lvec = (int) sqrtf((hi->hx - mb->xp) * (hi->hx - mb->xp) + (hi->hy - mb->yp) * (hi->hy - mb->yp));
                hi->nx =
                        hi->hx + (int) (lvec * cosf((((hi->deg + 0x80000) & 0xFFFFF) - 0x80000) * 3.1415927f
                        / 524288.0f));
                hi->ny =
                        hi->hy + (int) (lvec * sinf((((hi->deg + 0x80000) & 0xFFFFF) - 0x80000) * 3.1415927f
                        / 524288.0f));
            } else {
                hi->nx = mb->xp;
                hi->ny = hi->hy - (mb->yp - hi->hy);
                hi->deg = -mb->deg;
                hi->speed = mb->speed;
            }
            hi->nx--;
            if (mb->xq > mb->xp) {
                hi->hx++;
                hi->nx++;
            }
            if (mb->xq < mb->xp) {
                hi->hx--;
                hi->nx--;
            }
            hi->type = sp->type == SWT_US;
            hi->walltype = sp->type;
            hi->xcnt = hi->ycnt = -1;

            if (noef == 0 && sp->fid != -1) {
                BUBBLE *bp = &mb->field->bw.bubble[sp->bid];

                bp->reflectClock[sp->rid] = 0;
                hi->sid = i;
            } else {
                hi->sid = -1;
            }
            hi++;
            (*hq)++;
            break;
        case SWT_L:
        case SWT_LM:
            if (!(mb->xp >= mb->xq && mb->xq < sp->lim - mb->bubble.hr && mb->xp >= sp->lim - mb->bubble.hr)) {
                break;
            }
            hy = (int) (mb->yq + (sp->lim - mb->bubble.hr - mb->xq)
                    / tanf((((-mb->deg + 0x40000) & 0xFFFFF) - 0x80000) * 3.1415927f / 524288.0f));
            if (!(hy >= sp->min - mb->bubble.hr && hy <= sp->max + mb->bubble.hr)) {
                break;
            }
            hi->hy = hy;
            hi->hx = sp->lim - mb->bubble.hr;

            if (sp->type == SWT_LM && WYL) {
                int tmpSpeed;
                int lvec;

                zx = mb->speed * cosf(ANG2RAD(mb->deg));
                zy = mb->speed * sinf(ANG2RAD(mb->deg))
                        + (gameStatus.rtype != 1 ? -WYL : WYL);
                hi->deg = 0x80000 - (int) (atan2f(zy, zx) * 524288.0f / 3.1415927f);
                tmpSpeed = (int) sqrtf(zx * zx + zy * zy);
                hi->speed = MAX(mb->speed, tmpSpeed);
                lvec = (int) sqrtf((hi->hx - mb->xp) * (hi->hx - mb->xp) + (hi->hy - mb->yp) * (hi->hy - mb->yp));
                hi->nx =
                        hi->hx + (int) (lvec * cosf((((hi->deg + 0x80000) & 0xFFFFF) - 0x80000) * 3.1415927f
                        / 524288.0f));
                hi->ny =
                        hi->hy + (int) (lvec * sinf((((hi->deg + 0x80000) & 0xFFFFF) - 0x80000) * 3.1415927f
                        / 524288.0f));
            } else {
                hi->nx = hi->hx - (mb->xp - hi->hx);
                hi->ny = mb->yp;
                hi->deg = 0x80000 - mb->deg;
                hi->speed = mb->speed;
            }
            hi->nx--;
            if (mb->yq > mb->yp) {
                hi->hy++;
                hi->ny++;
            }
            if (mb->yq < mb->yp) {
                hi->hy--;
                hi->ny--;
            }
            hi->type = HT_BOUND;
            hi->walltype = sp->type;
            hi->xcnt = hi->ycnt = -1;

            if (noef == 0 && sp->fid != -1) {
                BUBBLE *bp = &mb->field->bw.bubble[sp->bid];

                bp->reflectClock[sp->rid] = 0;
                hi->sid = i;
            } else {
                hi->sid = -1;
            }
            hi++;
            (*hq)++;
            break;
        }
    }
}

static const signed char slantDt[][6][3][2] = {
    {
        {
            "\377",
            { 0, 1 },
            { 0, -1 }
        },
        {
            { 0, -1 },
            "\377",
            { 1, -1 }
        },
        {
            { 1, -1 },
            { 0, -1 },
            { 1 }
        },
        {
            { 1 },
            { 1, -1 },
            { 1, 1 }
        },
        {
            { 1, 1 },
            { 1 },
            { 0, 1 }
        },
        {
            { 0, 1 },
            { 1, 1 },
            "\377"
        }
    },
    {
        {
            "\377",
            { -1, 1 },
            { -1, -1 }
        },
        {
            { -1, -1 },
            "\377",
            { 0, -1 }
        },
        {
            { 0, -1 },
            { -1, -1 },
            { 1 }
        },
        {
            { 1 },
            { 0, -1 },
            { 0, 1 }
        },
        {
            { 0, 1 },
            { 1 },
            { -1, 1 }
        },
        {
            { -1, 1 },
            { 0, 1 },
            "\377"
        }
    }
};

/*
================
checkBubbleToBubble

Adds the hits with bubbles to hi.
================
*/
void checkBubbleToBubble(MBUBBLE *mb, BUBBLEWORK *bw, HITINFO *hi, int *hq)
{
    int x;
    int y;
    int min;    // unused in the original as well
    int max;    // unused in the original as well
    int hx;    // unused in the original as well
    int hy;    // unused in the original as well
    BUBBLE *bp;
    sceVu0FMATRIX m;
    sceVu0FMATRIX mr;
    sceVu0FVECTOR v[2];
    FIELD *field;

    field = bw->field;

    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(mr, m, ANG2RAD(mb->deg));
    sceVu0RotMatrixZ(m, m, ANG2RAD(-mb->deg));

    for (y = 0; y < bw->ynum; y++) {
        for (x = -1; x < bw->xnum; x++) {
            int r;
            int fakeX;
            int orgX;
            int fakeY;
            int orgY;

            if (((y + bw->field->dlevel) & 1) && x == -1) {
                continue;
            }
            bp = &bw->bubble[bw->xnum * y + x];
            fakeX = fakeY = -1;

            if (!((y + bw->field->dlevel) & 1)) {
                if (x == -1) {
                    bp++;
                    orgX = bp->xp;
                    orgY = bp->yp;
                    bp->xp -= 512;
                    fakeX = x + 1;
                    fakeY = y;
                } else if (x == bw->xnum - 1) {
                    bp--;
                    orgX = bp->xp;
                    orgY = bp->yp;
                    bp->xp += 512;
                    fakeX = x - 1;
                    fakeY = y;
                }
            }

            if (gameStatus.htype != -1 && x != -1 && (((y + bw->field->dlevel) & 1) || (x != -1 && x != bw->xnum - 1))
                    && field->HFwork[x * 2 + 1 - ((y + field->dlevel) & 1) + y * field->xnum * 2]
                    != field->HFwork[x * 2 + 1 - ((y + field->dlevel) & 1) + y * field->xnum * 2 + 1]) {
                if (field->HFwork[x * 2 + 1 - ((y + field->dlevel) & 1) + y * field->xnum * 2]) {
                    if (((mb->deg - 0x40000) & 0xFFFFF) < 0x80000) {
                        bp++;
                        orgX = bp->xp;
                        orgY = bp->yp;
                        bp->xp -= 512;
                        fakeX = x + 1;
                        fakeY = y;
                    } else {
                        // nothing under this test in the release
                    }
                } else if (((mb->deg + 0x40000) & 0xFFFFF) < 0x80000) {
                    bp--;
                    orgX = bp->xp;
                    orgY = bp->yp;
                    bp->xp += 512;
                    fakeX = x - 1;
                    fakeY = y;
                } else {
                    // nothing under this test in the release
                }
            }

            if ((bubbleQualTbl[mb->bubble.type].flag[0] & 0xF0) != 0x20 && (bubbleQualTbl[bp->type].flag[0] & 0xF0000)
                    && fakeX < 0) {
                signed char (*dt)[3][2];
                int tmx[3];
                int tmy[3];
                int dir;
                BUBBLE *fp[3];

                // runs once: a break leaves it
                do {
                    dt = &slantDt[(y + field->dlevel) & 1][((mb->deg + 87381) & 0xFFFFF) / 174762];

                    tmx[0] = x + (*dt)[0][0];
                    tmy[0] = y + (*dt)[0][1];
                    if (tmx[0] < 0 || tmx[0] > field->xnum - 1 || tmy[0] < 0 || tmy[0] > field->ynum - 1) {
                        break;
                    }
                    fp[0] = bw->bubble + tmx[0] + field->xnum * tmy[0];
                    if (!(bubbleQualTbl[fp[0]->type].flag[0] & 0xF0000)) {
                        break;
                    }

                    tmx[1] = x + (*dt)[1][0];
                    tmy[1] = y + (*dt)[1][1];
                    if (tmx[1] < 0 || tmx[1] > field->xnum - 1 || tmy[1] < 0 || tmy[1] > field->ynum - 1) {
                        break;
                    }
                    fp[1] = bw->bubble + tmx[1] + field->xnum * tmy[1];
                    if (bubbleQualTbl[fp[1]->type].flag[0] & 0xF0000) {
                        break;
                    }

                    tmx[2] = x + (*dt)[2][0];
                    tmy[2] = y + (*dt)[2][1];
                    if (tmx[2] < 0 || tmx[2] > field->xnum - 1 || tmy[2] < 0 || tmy[2] > field->ynum - 1) {
                        break;
                    }
                    fp[2] = bw->bubble + tmx[2] + field->xnum * tmy[2];
                    if (bubbleQualTbl[fp[2]->type].flag[0] & 0xF0000) {
                        break;
                    }

                    dir = (mb->deg & 0xFFFFF) - ((mb->deg + 87381) & 0xFFFFF) / 174762 * 174762;

                    if (dir > 0) {
                        orgX = fp[1]->xp;
                        orgY = fp[1]->yp;
                        fp[1]->xp = bp->xp;
                        fp[1]->yp = bp->yp;
                        bp = fp[1];
                        fakeX = tmx[1];
                        fakeY = tmy[1];
                    } else {
                        orgX = fp[2]->xp;
                        orgY = fp[2]->yp;
                        fp[2]->xp = bp->xp;
                        fp[2]->yp = bp->yp;
                        bp = fp[2];
                        fakeX = tmx[2];
                        fakeY = tmy[2];
                    }
                } while (0);
            }
            if (bubbleQualTbl[bp->type].flag[0] & 0xF0000) {
                if (fakeX >= 0) {
                    bp->xp = orgX;
                    bp->yp = orgY;
                }
            } else {
                v[1][0] = bp->xp - mb->xq;
                v[1][1] = bp->yp - mb->yq;
                sceVu0ApplyMatrix(v[1], m, v[1]);

                if ((int) v[1][1] >= mb->bubble.hr + bp->hr || (int) v[1][1] <= -(mb->bubble.hr + bp->hr)) {
                    if (fakeX >= 0) {
                        bp->xp = orgX;
                        bp->yp = orgY;
                    }
                } else {
                    v[0][0] = mb->xp - mb->xq;
                    v[0][1] = mb->yp - mb->yq;
                    sceVu0ApplyMatrix(v[0], m, v[0]);

                    r = (int) ((int) v[1][0] - sqrtf((mb->bubble.hr + bp->hr) * (mb->bubble.hr + bp->hr) - (int) v[1][1]
                            * (int) v[1][1]));

                    if (r < 0 || r > (int) v[0][0]) {
                        if (fakeX >= 0) {
                            bp->xp = orgX;
                            bp->yp = orgY;
                        }
                    } else {
                        v[1][0] = r;
                        v[1][1] = 0.0f;
                        sceVu0ApplyMatrix(v[1], mr, v[1]);
                        hi->hx = hi->nx = mb->xq + (int) v[1][0];
                        hi->hy = hi->ny = mb->yq + (int) v[1][1];

                        if (fakeX >= 0) {
                            int fx;
                            int fy;

                            findNearEmptyBubble2(field, bw, hi->hx, hi->hy, fakeX, fakeY, &fx, &fy);

                            if (fy == fakeY) {
                                if (fx < fakeX - 1 || fx > fakeX + 1) {
                                    bp->xp = orgX;
                                    bp->yp = orgY;
                                    continue;
                                }
                            } else if (fy != fakeY - 1 && fy != fakeY + 1) {
                                bp->xp = orgX;
                                bp->yp = orgY;
                                continue;
                            } else if (!((fakeY + field->dlevel) & 1)) {
                                if (fx < fakeX || fx > fakeX + 1) {
                                    bp->xp = orgX;
                                    bp->yp = orgY;
                                    continue;
                                }
                            } else if (fx < fakeX - 1 || fx > fakeX) {
                                bp->xp = orgX;
                                bp->yp = orgY;
                                continue;
                            }
                        }

                        hi->type = HT_STICK_BUBBLE;
                        hi->xcnt = fakeX < 0 ? x : fakeX;
                        hi->ycnt = fakeX >= 0 ? fakeY : y;
                        hi->tx = bp->xp;
                        hi->ty = bp->yp;
                        if (fakeX >= 0) {
                            bp->xp = orgX;
                            bp->yp = orgY;
                        }
                        hi++;
                        (*hq)++;
                    }
                }
            }
        }
    }
}

/*
================
checkBubbleFirst

The nearest hit. Its number goes to *hq.
================
*/
void checkBubbleFirst(MBUBBLE *mb, HITINFO *hi, int *hq)
{
    int i;
    int l;
    int lt;
    int result;

    result = 0;
    l = (hi->hx - mb->xq) * (hi->hx - mb->xq) + (hi->hy - mb->yq) * (hi->hy - mb->yq);
    hi++;
    (*hq)--;

    for (i = 1; (*hq)-- > 0; i++, hi++) {
        if (l > (lt = (hi->hx - mb->xq) * (hi->hx - mb->xq) + (hi->hy - mb->yq) * (hi->hy - mb->yq))) {
            l = lt;
            result = i;
        }
    }

    *hq = result;
}

/*
================
initBubbleChain
================
*/
void initBubbleChain(FIELD *field)
{
    field->chainCheckFg = 0;
}

/*
================
checkBubble

What the last shot set off.
================
*/
void checkBubble(FIELD *field, BUBBLEWORK *bw)
{
    int id = field->chainX + bw->xnum * field->chainY;
    BubbleDetailTbl *btbl = bubbleDetailTbl[gameStatus.ballSet];

    if (field->chainCheckFg == 0) {
        return;
    }

    if (bw->bubble[id].type == BT_NONE) {
        field->chainEndFg0 = 1;
    } else if (btbl[bw->bubble[id].type].hitfg & 1) {
        checkBubbleShotStar(field, bw);
    } else {
        if (checkBubbleStar(field, bw, field->chainX, field->chainY)) {
            return;
        }
        checkBubbleChain(field, bw);

        if (checkBubbleLarge(field, bw, field->chainX, field->chainY)) {
            checkBubbleSolid(field, bw);
        }
    }
}

/*
================
checkBubbleChain

Three or more of one colour burst, and what hung on them falls.
================
*/
void checkBubbleChain(FIELD *field, BUBBLEWORK *bw)
{
    // RULE-EXCEPTION: R35, some bodies here have no braces: with them sxy and the r of SE_ON share their places on the
    // stack in
    // another way

    int i;
    int x;
    int y;
    int chainNum;
    int rchain;
    int result;
    int fallTiming;
    int lineFallTiming;
    int to_bubble_type;
    int base_x;
    int base_y;
    int maxChainNum;
    int fallen;
    int rainbow_changed;
    BUBBLE *bp;

    base_x = bw->field->baseXp;
    base_y = bw->field->baseYp;

    to_bubble_type = bw->bubble[field->chainX + bw->xnum * field->chainY].type;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        bp->chfg = 0;
    }

    chainNum = checkBubbleChain0(field, bw, field->chainX, field->chainY, to_bubble_type);

    if (gameStatus.mode) {
        for (i = 0; i < bw->xnum - 1; i++) {
            checkSolidChain0(field, bw, i, 0, 1);
        }
    }
    for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
        for (x = 0; x < bw->xnum; x++, bp++)
            if (bp->type == BT_SITEN) {
                checkSolidChain0(field, bw, x, y, 0);
            }
    }
    if (chainNum > 2) {
        int fallNum;
        int maxID;

        maxID = bw->num - 1;

        field->destroyed = 1;

        for (i = bw->num - 1, bp = &bw->bubble[i]; i >= 0; i--, bp--)
            if (bp->type != BT_NONE && !(bp->chfg & 0xF)) {
                maxID = i;
                break;
            }

        result = rainbow_changed = 0;

        for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++)
            if ((bp->chfg & 0xF0) == 0x80) {
                sXY sxy;

                bp->type = to_bubble_type;
                if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x10 || bp->type == BT_OJAMA) {
                    bp->dataCtr = 0;
                    bp->leftAnmCnt = (krand() * 300) >> 15;
                } else {
                    bp->leftAnmCnt = -2;
                }
                result |= checkBubbleLarge(field, bw, i % bw->xnum, i / bw->xnum);
                rainbow_changed = 1;
                sxy.x = (bp->xp + base_x) >> 4;
                sxy.y = (bp->yp + base_y) >> 4;
                startEffect(52, &sxy);
            }
        if (rainbow_changed)
            SE_ON(SE_RAINBOW_CHANGE);
        lineFallTiming = fallen = fallNum = 0;

        for (y = bw->ynum - 1; y >= 0; y--) {
            int falled = 0;

            fallTiming = lineFallTiming;

            for (x = 0; x < bw->xnum; x++) {
                sXY sxy;

                bp = &bw->bubble[bw->xnum * y + x];

                if (bubbleQualTbl[bp->type].flag[0] & 0xF0000) {
                    continue;
                }
                switch (bp->chfg & 0xF) {
                case 0:
                    fallen += fallBubble(field, bp, fallTiming);
                    fallTiming++;
                    fallNum++;
                    falled = 1;
                    break;
                case 1:
                    sxy.x = (bp->xp + base_x) >> 4;
                    sxy.y = (bp->yp + base_y) >> 4;
                    startEffect(BEtbl[bp->type][0], &sxy);
                    startEffect(BEtbl[bp->type][1], &sxy);
                    startEffect(BECtbl[bp->type], &sxy);
                    startEffect(23, &sxy);
                    addScore(&pl[field->id], 1);
                    SE_ON(SE_FALL_1);
                    bp->type = BT_NONE;
                    break;
                }
            }

            if (falled) {
                lineFallTiming += bw->xnum / 2;
            }
        }
        if (fallen)
            SE_ON(SE_FALL_2);

        if (gameStatus.mode && chainNum > 2) {
            addDamage(pl[field->id].op,
                    ((chainNum - 3) * 4096 + fallNum * attackConstTbl[pl[field->id].type]) * pl[field->id].op->hdc
                    / 4096);
        }
        if (fallNum) {
            addFallScore(&pl[field->id], fallNum, chainNum == 3);
        }
        attackPlayerAction(&pl[field->id], fallNum);

        if (fallNum == 0) {
            // nothing under this test in the release
        } else if (fallNum < 4)
            SE_ON(SE_POINT1);
        else if (fallNum < 7)
            SE_ON(SE_POINT2);
        else if (fallNum < 10)
            SE_ON(SE_POINT3);
        else
            SE_ON(SE_POINT4);
        if (chainNum == 3)
            SE_ON(SE_DISPOSE_BUBBLE);
        else
            SE_ON(SE_DISPOSE_BUBBLE_MORE);
    } else if (chainNum == 2) {
        for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
            sXY sxy;

            if ((bp->chfg & 0xF) == 1) {
                sxy.x = (bp->xp + field->baseXp) >> 4;
                sxy.y = (bp->yp + field->baseYp) >> 4;
                startBright(46, &sxy, field);
            }
        }
    }

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        bp->rfg = bp->chfg == 130;
    }

    rchain = 0;
    maxChainNum = 0;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++)
        if (bp->rfg) {
            {
                int i;
                BUBBLE *bp;

                for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
                    bp->chfg = 0;
                }
            }

            chainNum = checkBubbleChain0(field, bw, i % bw->xnum, i / bw->xnum, to_bubble_type);

            if (chainNum > 2) {
                rchain = 1;
            } else {
                bp->rfg = 0;
            }
            if (chainNum > maxChainNum) {
                maxChainNum = chainNum;
            }
        }

    if (rchain) {
        bw->field->rchainCheckLeftTime = 30;
        bw->field->rchainCheckBubbleType = to_bubble_type;
        bw->field->rchainCount = 0;
        bw->field->rchainCheckChainNum = maxChainNum;
    } else {
        bw->field->chainEndFg0 = 1;
    }

    checkBubbleSolid(field, bw);
}

/*
================
checkBubbleRainbow

guess: rainbow bubbles beside a chain take its colour, and burst in turn. mode 0 waits until the time for that is
over.
================
*/
void checkBubbleRainbow(FIELD *field, BUBBLEWORK *bw, int mode)
{
    // RULE-EXCEPTION: R35, some bodies here have no braces: with them sxy and the r of SE_ON share their places on the
    // stack in
    // another way

    int i;
    int x;
    int y;
    int chainNum;
    int rchain;
    int result;
    int fallTiming;
    int lineFallTiming;
    int base_x;
    int base_y;
    int maxChainNum;
    int fallen;
    int rainbow_changed;
    BUBBLE *bp;

    base_x = bw->field->baseXp;
    base_y = bw->field->baseYp;

    if (mode == 0) {
        if (bw->field->rchainCheckLeftTime) {
            if (--bw->field->rchainCheckLeftTime) {
                return;
            } else {
                bw->field->rchainCount++;
            }
        } else {
            return;
        }
    }

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        bp->chfg = 0;
    }

    if (bw->field->rchainCheckChainNum == 3) {
        SE_ON(SE_DISPOSE_BUBBLE);
    } else {
        SE_ON(SE_DISPOSE_BUBBLE_MORE);
    }

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++)
        if (bp->rfg) {
            checkBubbleChain0(field, bw, i % bw->xnum, i / bw->xnum, bp->type);
            bp->chfg = 1;
        }
    if (gameStatus.mode) {
        for (i = 0; i < bw->xnum - 1; i++) {
            checkSolidChain0(field, bw, i, 0, 1);
        }
    }
    for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
        for (x = 0; x < bw->xnum; x++, bp++)
            if (bp->type == BT_SITEN) {
                checkSolidChain0(field, bw, x, y, 0);
            }
    }
    {
        int chainNum;
        int fallNum;
        int maxID;

        maxID = bw->num - 1;

        for (i = bw->num - 1, bp = &bw->bubble[i]; i >= 0; i--, bp--)
            if (bp->type != BT_NONE && !(bp->chfg & 0xF)) {
                maxID = i;
                break;
            }

        result = rainbow_changed = 0;

        for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++)
            if ((bp->chfg & 0xF0) == 0x80) {
                sXY sxy;

                bp->type = bp->cht;
                if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x10 || bp->type == BT_OJAMA) {
                    bp->dataCtr = 0;
                    bp->leftAnmCnt = (krand() * 300) >> 15;
                } else {
                    bp->leftAnmCnt = -2;
                }
                result |= checkBubbleLarge(field, bw, i % bw->xnum, i / bw->xnum);
                rainbow_changed = 1;
                sxy.x = (bp->xp + base_x) >> 4;
                sxy.y = (bp->yp + base_y) >> 4;
                startEffect(52, &sxy);
            }
        if (rainbow_changed)
            SE_ON(SE_RAINBOW_CHANGE);
        fallen = 0;
        lineFallTiming = chainNum = fallNum = 0;

        for (y = bw->ynum - 1; y >= 0; y--) {
            int falled = 0;

            fallTiming = lineFallTiming;

            for (x = 0; x < bw->xnum; x++) {
                sXY sxy;

                bp = &bw->bubble[bw->xnum * y + x];

                if (bubbleQualTbl[bp->type].flag[0] & 0xF0000) {
                    continue;
                }
                switch (bp->chfg & 0xF) {
                case 0:
                    fallen += fallBubble(field, bp, fallTiming);
                    fallNum++;
                    fallTiming++;
                    falled = 1;
                    break;
                case 1:
                    sxy.x = (bp->xp + base_x) >> 4;
                    sxy.y = (bp->yp + base_y) >> 4;
                    startEffect(BEtbl[bp->type][0], &sxy);
                    startEffect(BEtbl[bp->type][1], &sxy);
                    startEffect(BECtbl[bp->type], &sxy);
                    SE_ON(SE_FALL_1);
                    {
                        int cnt = bw->field->rchainCount;

                        if (cnt > 4) {
                            cnt = 4;
                        }
                        startEffect(cnt + 23, &sxy);
                        addScore(&pl[field->id], cnt + 1);
                    }
                    bp->type = BT_NONE;
                    chainNum++;
                    break;
                }
            }

            if (falled) {
                lineFallTiming += bw->xnum / 2;
            }
        }
        if (fallen)
            SE_ON(SE_FALL_2);
        if (fallNum == 0) {
            // nothing under this test in the release
        } else if (fallNum < 4)
            SE_ON(SE_POINT1);
        else if (fallNum < 7)
            SE_ON(SE_POINT2);
        else if (fallNum < 10)
            SE_ON(SE_POINT3);
        else
            SE_ON(SE_POINT4);
        if (gameStatus.mode && chainNum > 2) {
            addDamage(pl[field->id].op,
                    ((chainNum - 3) * 4096 + fallNum * attackConstTbl[pl[field->id].type]) * pl[field->id].op->hdc
                    / 4096);
        }
        if (fallNum) {
            addFallScore(&pl[field->id], fallNum, 0);
        }
        attackPlayerAction(&pl[field->id], fallNum);
    }

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        bp->rfg = bp->chfg == 130;
    }

    rchain = 0;
    maxChainNum = 0;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++)
        if (bp->rfg) {
            {
                int i;
                BUBBLE *bp;

                for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
                    bp->chfg = 0;
                }
            }

            chainNum = checkBubbleChain0(field, bw, i % bw->xnum, i / bw->xnum, bp->type);

            if (chainNum > 2) {
                rchain = 1;
            } else {
                bp->rfg = 0;
            }
            if (chainNum > maxChainNum) {
                maxChainNum = chainNum;
            }
        }
    bw->field->rchainCheckChainNum = maxChainNum;

    if (rchain) {
        bw->field->rchainCheckLeftTime = 30;
    } else {
        bw->field->chainEndFg0 = 1;
    }

    checkBubbleSolid(field, bw);
}

/*
================
checkChainReaction

guess: falling bubbles fly to where they make three of their colour.
================
*/
int checkChainReaction(FIELD *field, MBUBBLEWORK *mbw)
{
    int startChain;
    CCRWORK cw[32];
    unsigned char cwi[2][32];
    int mbSortNum;
    unsigned int mbSortBuf[100][3];

    if (gameStatus.isChain == 0) {
        if (field->chainEndFg0) {
            field->chainEndFg0 = 0;
            field->chainEndFg = 1;

            releaseWaitingBubbles(mbw);
        }

        return;
    }

    if (field->inChainReaction) {
        if (field->crnum == 0) {
            int i;
            BUBBLE *bp;

            field->chainEndFg0 = 0;

            field->inChainReaction = 0;

            for (i = 0, bp = field->bw.bubble; i < field->bw.num; i++, bp++) {
                if (bp->type != BT_NONE && bp->rfg) {
                    checkBubbleStar(field, &field->bw, i % field->xnum, i / field->xnum);
                }
            }

            for (i = 0, bp = field->bw.bubble; i < field->bw.num; i++, bp++) {
                if (bp->type != BT_NONE && bp->rfg) {
                    checkBubbleLarge(field, &field->bw, i % field->xnum, i / field->xnum);
                }
            }

            checkBubbleRainbow(field, &field->bw, 1);
        } else {
            return;
        }
    }

    if (field->chainEndFg0 == 0) {
        return;
    }
    if (field->nowFallingBubbles == 0) {
        field->chainEndFg0 = 0;
        field->chainEndFg = 1;

        releaseWaitingBubbles(mbw);
        return;
    }

    field->nowFallingBubbles = 0;
    {
        int checked;

        checked = checkChainReactionSub(field, &field->bw, cw);
        if (checked == 0) {
            field->chainEndFg0 = 0;
            field->chainEndFg = 1;

            releaseWaitingBubbles(mbw);
            return;
        }
        {
            int i;
            int j;
            int key;    // unused in the original as well: the debug info lists it and the stack frame has room for it
            int ci;

            for (ci = 0; ci < checked; ci++) {
                cwi[0][ci] = cw[ci].id;

                cwi[1][ci] = ci;
            }

            for (i = 0; i < checked - 1; i++) {
                for (j = i + 1; j < checked; j++) {
                    if ((unsigned int) cwi[0][i] < cwi[0][j]) {
                        unsigned char ct;

                        ct = cwi[0][i];
                        cwi[0][i] = cwi[0][j];
                        cwi[0][j] = ct;
                        ct = cwi[1][i];
                        cwi[1][i] = cwi[1][j];
                        cwi[1][j] = ct;
                    }
                }
            }
            for (ci = 0; ci < checked; ci++) {
            }
        }
        {
            int i;
            int j;
            MBUBBLE *mb;

            mbSortNum = 0;

            for (i = 0, mb = mbw->mbubble; i < 127; i++, mb++) {
                if (mb->stat == MBS_FALL && mb->fallWaitFg == 1) {
                    mbSortBuf[mbSortNum][0] = i;
                    mbSortBuf[mbSortNum][1] = mb->xp;
                    mbSortBuf[mbSortNum][2] = mb->yp;

                    mbSortNum++;
                }
            }
            for (i = 0; i < mbSortNum - 1; i++) {
                for (j = i + 1; j < mbSortNum; j++) {
                    if (mbSortBuf[j][2] > mbSortBuf[i][2]
                            || (mbSortBuf[j][2] == mbSortBuf[i][2] && mbSortBuf[j][1] > mbSortBuf[i][1])) {
                        int swap;

                        swap = mbSortBuf[j][0];
                        mbSortBuf[j][0] = mbSortBuf[i][0];
                        mbSortBuf[i][0] = swap;
                        swap = mbSortBuf[j][1];
                        mbSortBuf[j][1] = mbSortBuf[i][1];
                        mbSortBuf[i][1] = swap;
                        swap = mbSortBuf[j][2];
                        mbSortBuf[j][2] = mbSortBuf[i][2];
                        mbSortBuf[i][2] = swap;
                    }
                }
            }
        }

        startChain = 0;
        field->crnum = 0;
        {
            int i;
            int cnt;
            MBUBBLE *mb;
            int base_x;
            int base_y;

            base_x = field->baseXp;
            base_y = field->baseYp;

            for (i = 0, cnt = 0; i < mbSortNum; i++) {
                mb = &mbw->mbubble[mbSortBuf[i][0]];

                if (mb->stat == MBS_FALL && mb->fallWaitFg == 1) {
                    int ci;

                    for (ci = 0; ci < checked; ci++) {
                        if (cw[cwi[1][ci]].type == mb->bubble.type) {
                            mb->x = mb->xp;
                            mb->y = mb->yp;
                            mb->stat = MBS_CHAIN;
                            mb->chainID = cw[cwi[1][ci]].tid;
                            cw[cwi[1][ci]].type = -1;
                            startChain = 1;
                            field->crnum++;
                            break;
                        }
                    }

                    mb->gap = 0;
                }
            }
        }

        releaseWaitingBubbles(mbw);

        if (startChain) {
            field->inChainReaction = 1;
        } else {
            field->chainEndFg0 = 0;
            field->chainEndFg = 1;
        }
    }
}

/*
================
checkBubbleSurface
================
*/
int checkBubbleSurface(FIELD *field, BUBBLEWORK *bw)
{
    int i;
    int result;
    BUBBLE *bp;
    int base_x;
    int base_y;

    base_x = bw->field->baseXp;
    base_y = bw->field->baseYp;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        bp->chfg = 0;
    }

    result = 0;
    for (i = 0; i < bw->xnum - 1; i++) {
        checkBubbleEmpty0(field, bw, i, bw->ynum - 1, &result);
    }
    return result;
}

/*
================
checkBubbleKind

The colours that are in the field, as bits.
================
*/
int checkBubbleKind(BUBBLEWORK *bw)
{
    int i;
    int result = 0;
    BUBBLE *bp;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        if (bp->type < BT_SBLACK) {
            result |= 1 << bp->type;
        } else if (bp->type >= BT_LBLACK && bp->type < BT_EBLACK) {
            result |= 1 << (bp->type - BT_LBLACK);
        }
    }
    return result;
}

/*
================
checkBubbleSolid

Lets fall what no longer hangs on anything.
================
*/
void checkBubbleSolid(FIELD *field, BUBBLEWORK *bw)
{
    // RULE-EXCEPTION: R35, some bodies here have no braces: with them sxy and the r of SE_ON share their places on the
    // stack in
    // another way

    int i;
    int x;
    int y;
    int chainNum;    // unused in the original as well
    int rchain;    // unused in the original as well
    int lineFallTiming;
    int fallTiming;
    int to_bubble_type;    // unused in the original as well
    int fallNum;
    int fallen;
    BUBBLE *bp;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        bp->chfg = 0;
    }
    if (gameStatus.mode) {
        for (i = 0; i < bw->xnum - 1; i++) {
            checkSolidChain0(field, bw, i, 0, 1);
        }
    }
    for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
        for (x = 0; x < bw->xnum; x++, bp++) {
            if (bp->type == BT_SITEN) {
                checkSolidChain0(field, bw, x, y, 0);
            }
        }
    }
    {
        int maxID = bw->num - 1;

        for (i = bw->num - 1, bp = &bw->bubble[i]; i >= 0; i--, bp--) {
            if (bp->type != BT_NONE && !(bp->chfg & 0xF)) {
                maxID = i;
                break;
            }
        }

        lineFallTiming = 0;
        fallNum = 0;
        fallen = 0;

        for (y = bw->ynum - 1; y >= 0; y--) {
            int falled = 0;

            fallTiming = lineFallTiming;

            for (x = 0; x < bw->xnum; x++) {
                bp = &bw->bubble[bw->xnum * y + x];

                if (bubbleQualTbl[bp->type].flag[0] & 0xF0000) {
                    continue;
                }
                if (!(bp->chfg & 0xF)) {
                    fallen += fallBubble(field, bp, fallTiming);
                    fallTiming++;
                    fallNum++;
                    falled = 1;
                }
            }

            if (falled) {
                lineFallTiming += bw->xnum / 2;
            }
        }
        if (fallen)
            SE_ON(SE_FALL_2);

        if (gameStatus.mode && fallNum) {
            addDamage(pl[field->id].op,
                    (fallNum * attackConstTbl[pl[field->id].type] - 12288) * pl[field->id].op->hdc / 4096);
        }
        if (fallNum) {
            addFallScore(&pl[field->id], fallNum, 0);
        }
        attackPlayerAction(&pl[field->id], fallNum);

        if (fallNum == 0) {
            // nothing under this test in the release
        } else if (fallNum < 4)
            SE_ON(SE_POINT1);
        else if (fallNum < 7)
            SE_ON(SE_POINT2);
        else if (fallNum < 10)
            SE_ON(SE_POINT3);
        else
            SE_ON(SE_POINT4);
    }
    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        bp->chfg = 0;
    }

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        if (bubbleQualTbl[bp->type].flag[0] & 0xF) {
            checkSolidAlone0(field, bw, i % bw->xnum, i / bw->xnum);
        }
    }
    fallen = 0;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        if (bp->type == BT_SITEN && bp->chfg == 0) {
            newREraseMBubble(field, bp);
            bp->type = BT_NONE;
            fallen = 1;
        }
    }

    if (fallen) {
        for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
            bp->chfg = 0;
        }
        if (gameStatus.mode) {
            for (i = 0; i < bw->xnum - 1; i++) {
                checkSolidChain0(field, bw, i, 0, 1);
            }
        }
        for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
            for (x = 0; x < bw->xnum; x++, bp++) {
                if (bp->type == BT_SITEN) {
                    checkSolidChain0(field, bw, x, y, 0);
                }
            }
        }
        {
            int maxID = bw->num - 1;

            for (i = bw->num - 1, bp = &bw->bubble[i]; i >= 0; i--, bp--) {
                if (bp->type != BT_NONE && !(bp->chfg & 0xF)) {
                    maxID = i;
                    break;
                }
            }

            lineFallTiming = 0;

            for (y = bw->ynum - 1; y >= 0; y--) {
                int falled = 0;

                fallTiming = lineFallTiming;

                for (x = 0; x < bw->xnum; x++) {
                    bp = &bw->bubble[bw->xnum * y + x];

                    if (bubbleQualTbl[bp->type].flag[0] & 0xF0000) {
                        continue;
                    }
                    if (!(bp->chfg & 0xF)) {
                        fallBubble(field, bp, fallTiming);
                        fallTiming++;
                        falled = 1;
                    }
                }

                if (falled) {
                    lineFallTiming += bw->xnum / 2;
                }
            }
        }
    }
}

/*
================
checkBubbleLarge

Whether the bubble at (x, y) touches large ones of its colour, and what happens then.
================
*/
int checkBubbleLarge(FIELD *field, BUBBLEWORK *bw, int x, int y)
{
    int i;
    int lid;
    int result;
    int id;
    int to_bubble_type;
    BUBBLE *bp;
    BUBBLE *bt;

    id = x + bw->xnum * y;

    bp = &bw->bubble[id];

    to_bubble_type = bp->type;

    result = 0;

    if ((y + field->dlevel) & 1) {
        if (x) {
            if ((bubbleQualTbl[bp[-1].type].flag[0] & 0xF0) == 0x40) {
                bt = &bp[(lid = bp[-1].lmid) - 1];
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid - 1);
                }
            }
        }
        if (x != bw->xnum - 1) {
            if ((bubbleQualTbl[bp[1].type].flag[0] & 0xF0) == 0x40) {
                bt = &bp[(lid = bp[1].lmid) + 1];
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid + 1);
                }
            }
        }
        if (x && y) {
            if ((bubbleQualTbl[bp[-bw->xnum - 1].type].flag[0] & 0xF0) == 0x40) {
                bt = bp - bw->xnum + ((lid = bp[-bw->xnum - 1].lmid) - 1);
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid - bw->xnum - 1);
                }
            }
        }
        if (x != bw->xnum - 1 && y) {
            if ((bubbleQualTbl[bp[-bw->xnum].type].flag[0] & 0xF0) == 0x40) {
                bt = bp - bw->xnum + (lid = bp[-bw->xnum].lmid);
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid - bw->xnum);
                }
            }
        }
        if (x && y != bw->ynum - 1) {
            if ((bubbleQualTbl[bp[bw->xnum - 1].type].flag[0] & 0xF0) == 0x40) {
                bt = bp + bw->xnum + ((lid = bp[bw->xnum - 1].lmid) - 1);
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid + bw->xnum - 1);
                }
            }
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1) {
            if ((bubbleQualTbl[bp[bw->xnum].type].flag[0] & 0xF0) == 0x40) {
                bt = bp + bw->xnum + (lid = bp[bw->xnum].lmid);
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid + bw->xnum);
                }
            }
        }
    } else {
        if (x) {
            if ((bubbleQualTbl[bp[-1].type].flag[0] & 0xF0) == 0x40) {
                bt = &bp[(lid = bp[-1].lmid) - 1];
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid - 1);
                }
            }
        }
        if (x != bw->xnum - 2) {
            if ((bubbleQualTbl[bp[1].type].flag[0] & 0xF0) == 0x40) {
                bt = &bp[(lid = bp[1].lmid) + 1];
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid + 1);
                }
            }
        }
        if (y) {
            if ((bubbleQualTbl[bp[-bw->xnum].type].flag[0] & 0xF0) == 0x40) {
                bt = bp - bw->xnum + (lid = bp[-bw->xnum].lmid);
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid - bw->xnum);
                }
            }
        }
        if (y) {
            if ((bubbleQualTbl[bp[-bw->xnum + 1].type].flag[0] & 0xF0) == 0x40) {
                bt = bp - bw->xnum + ((lid = bp[-bw->xnum + 1].lmid) + 1);
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid - bw->xnum + 1);
                }
            }
        }
        if (y != bw->ynum - 1) {
            if ((bubbleQualTbl[bp[bw->xnum].type].flag[0] & 0xF0) == 0x40) {
                bt = bp + bw->xnum + (lid = bp[bw->xnum].lmid);
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid + bw->xnum);
                }
            }
        }
        if (y != bw->ynum - 1) {
            if ((bubbleQualTbl[bp[bw->xnum + 1].type].flag[0] & 0xF0) == 0x40) {
                bt = bp + bw->xnum + ((lid = bp[bw->xnum + 1].lmid) + 1);
                bt->bigPoyoTrig = 1;
                bt->bigPoyoDeg = (int) (atan2f(bt->yp - bp->yp, bt->xp - bp->xp) * 524288.0f / 3.1415927f);

                if (bt->type - BT_LBLACK == to_bubble_type) {
                    result = 1;
                    workLargeBubble(field, bw, id + lid + bw->xnum + 1);
                }
            }
        }
    }
    if (result) {
        newExplMBubble(field, bp->type, bp->xp, bp->yp);
        SE_ON(SE_LBUBBLE_DISPOSE);
        bp->type = BT_NONE;

        for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
            if (bp->type >= 0 && bp->type < BT_SBLACK) {
                bp->type = to_bubble_type;
                if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x10 || bp->type == BT_OJAMA) {
                    bp->dataCtr = 0;
                    bp->leftAnmCnt = (krand() * 300) >> 15;
                } else {
                    bp->leftAnmCnt = -2;
                }
            }
        }
    }
    return result;
}

int LBEtbl[] = { 8, 2, 4, 5, 1, 7, 3, 6 };

/*
================
workLargeBubble

The large bubble id bursts, and the places around it are free.
================
*/
void workLargeBubble(FIELD *field, BUBBLEWORK *bw, int id)
{
    int x;
    int y;
    BUBBLE *bp;
    int base_x;
    int base_y;
    sXY sxy;

    bp = &bw->bubble[id];
    base_x = bw->field->baseXp;
    base_y = bw->field->baseYp;

    x = id & bw->xnum;
    y = id / bw->xnum;

    sxy.x = (bp->xp + base_x) >> 4;
    sxy.y = (bp->yp + base_y) >> 4;
    startEffect(LBEtbl[bp->type - BT_LBLACK], &sxy);
    newCdeathMBubble(field, bp->xp, bp->yp, bp->bigChackID);
    bp->type = BT_NONE;

    if (!((y + field->dlevel) & 1)) {
        bp[-bw->xnum].type = bp[-bw->xnum + 1].type = bp[-1].type = bp[1].type = bp[bw->xnum].type =
                bp[bw->xnum + 1].type = BT_NONE;
    } else {
        bp[-bw->xnum - 1].type = bp[-bw->xnum].type = bp[-1].type = bp[1].type = bp[bw->xnum - 1].type =
                bp[bw->xnum].type = BT_NONE;
    }
}

/*
================
checkBubbleStar

A star beside the bubble at (x, y) bursts with all bubbles of that colour.
================
*/
int checkBubbleStar(FIELD *field, BUBBLEWORK *bw, int x, int y)
{
    // RULE-EXCEPTION: R35, some bodies here have no braces: with them sxy and the r of SE_ON share their places on the
    // stack in
    // another way

    int i;
    int lid;    // unused in the original as well
    int result;
    int id;
    int to_bubble_type;
    BUBBLE *bp;
    int base_x;
    int base_y;
    int fallen;
    int lineFallTiming;
    int fallTiming;

    id = x + bw->xnum * y;

    bp = &bw->bubble[id];
    base_x = bw->field->baseXp;
    base_y = bw->field->baseYp;

    to_bubble_type = bp->type;

    result = 0;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        bp->chfg = 0;
    }
    bp = &bw->bubble[id];

    if ((y + field->dlevel) & 1) {
        if (x && bp[-1].type == BT_STAR) {
            bp[-1].chfg |= 1;
            putbw(bw);
            result = 1;
        }
        if (x != bw->xnum - 1 && bp[1].type == BT_STAR) {
            bp[1].chfg |= 1;
            putbw(bw);
            result = 1;
        }
        if (x && y && bp[-bw->xnum - 1].type == BT_STAR) {
            bp[-bw->xnum - 1].chfg |= 1;
            putbw(bw);
            result = 1;
        }
        if (x != bw->xnum - 1 && y && bp[-bw->xnum].type == BT_STAR) {
            bp[-bw->xnum].chfg |= 1;
            putbw(bw);
            result = 1;
        }
        if (x && y != bw->ynum - 1 && bp[bw->xnum - 1].type == BT_STAR) {
            bp[bw->xnum - 1].chfg |= 1;
            putbw(bw);
            result = 1;
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1 && bp[bw->xnum].type == BT_STAR) {
            bp[bw->xnum].chfg |= 1;
            putbw(bw);
            result = 1;
        }
    } else {
        if (x && bp[-1].type == BT_STAR) {
            bp[-1].chfg |= 1;
            putbw(bw);
            result = 1;
        }
        if (x != bw->xnum - 2 && bp[1].type == BT_STAR) {
            bp[1].chfg |= 1;
            putbw(bw);
            result = 1;
        }
        if (y && bp[-bw->xnum].type == BT_STAR) {
            bp[-bw->xnum].chfg |= 1;
            putbw(bw);
            result = 1;
        }
        if (y && bp[-bw->xnum + 1].type == BT_STAR) {
            bp[-bw->xnum + 1].chfg |= 1;
            putbw(bw);
            result = 1;
        }
        if (y != bw->ynum - 1 && bp[bw->xnum].type == BT_STAR) {
            bp[bw->xnum].chfg |= 1;
            putbw(bw);
            result = 1;
        }
        if (y != bw->ynum - 1 && bp[bw->xnum + 1].type == BT_STAR) {
            bp[bw->xnum + 1].chfg |= 1;
            putbw(bw);
            result = 1;
        }
    }

    if (result) {
        int fallNum;
        sXY raySxy[2];
        int maxID;

        maxID = bw->num - 1;

        raySxy[0].x = (bw->bubble[id].xp + base_x) >> 4;
        raySxy[0].y = (bw->bubble[id].yp + base_y) >> 4;
        for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
            if (bp->type == to_bubble_type) {
                bp->chfg |= 1;
                putbw(bw);
                raySxy[1].x = (bp->xp + base_x) >> 4;
                raySxy[1].y = (bp->yp + base_y) >> 4;
                startBRay(raySxy, &raySxy[1]);
            }
        }
        if (gameStatus.mode) {
            for (i = 0; i < bw->xnum - 1; i++) {
                checkSolidChain0(field, bw, i, 0, 1);
            }
        }
        for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
            for (x = 0; x < bw->xnum; x++, bp++) {
                if (bp->type == BT_SITEN) {
                    checkSolidChain0(field, bw, x, y, 0);
                }
            }
        }
        for (i = bw->num - 1, bp = &bw->bubble[i]; i >= 0; i--, bp--) {
            if (bp->type != BT_NONE && !(bp->chfg & 0xF)) {
                maxID = i;
                break;
            }
        }

        fallen = 0;
        lineFallTiming = fallNum = 0;

        for (y = bw->ynum - 1; y >= 0; y--) {
            int falled = 0;

            fallTiming = lineFallTiming;

            for (x = 0; x < bw->xnum; x++) {
                sXY sxy;

                bp = &bw->bubble[bw->xnum * y + x];

                if (bubbleQualTbl[bp->type].flag[0] & 0xF0000) {
                    continue;
                }
                switch (bp->chfg & 0xF) {
                case 0:
                    fallen += fallBubble(field, bp, fallTiming);
                    fallNum++;
                    fallTiming++;
                    falled++;
                    break;
                case 1:
                    sxy.x = (bp->xp + base_x) >> 4;
                    sxy.y = (bp->yp + base_y) >> 4;
                    if (bp->type != BT_STAR) {
                        startEffect(BEtbl[bp->type][0], &sxy);
                        startEffect(BEtbl[bp->type][1], &sxy);
                        startEffect(BECtbl[bp->type], &sxy);
                        startEffect(23, &sxy);
                        addScore(&pl[field->id], 1);
                        SE_ON(SE_FALL_1);
                    }
                    bp->type = BT_NONE;
                    break;
                }
            }

            if (falled) {
                lineFallTiming += bw->xnum / 2;
            }
        }
        if (fallen)
            SE_ON(SE_FALL_2);
        if (fallNum == 0) {
            // nothing under this test in the release
        } else if (fallNum < 4)
            SE_ON(SE_POINT1);
        else if (fallNum < 7)
            SE_ON(SE_POINT2);
        else if (fallNum < 10)
            SE_ON(SE_POINT3);
        else
            SE_ON(SE_POINT4);
        if (gameStatus.mode && fallNum) {
            addDamage(pl[field->id].op,
                    (fallNum * attackConstTbl[pl[field->id].type] - 12288) * pl[field->id].op->hdc / 4096);
        }
        if (fallNum) {
            addFallScore(&pl[field->id], fallNum, 0);
        }
        attackPlayerAction(&pl[field->id], fallNum);

        SE_ON(SE_STAR_BUBBLE);
    }

    if (result) {
        bw->field->chainEndFg0 = 1;
    }
    checkBubbleSolid(bw->field, bw);

    return result;
}

/*
================
checkBubbleChain0

Marks the bubbles of one colour from (x, y) on. Returns their number.
================
*/
int checkBubbleChain0(FIELD *field, BUBBLEWORK *bw, int x, int y, int type)
{
    int result;

    if (bw->bubble[bw->xnum * y + x].type == BT_RAINBOW) {
        bw->bubble[bw->xnum * y + x].chfg |= 0x80;
        bw->bubble[bw->xnum * y + x].cht = type;
    }
    putbw(bw);

    if ((bw->bubble[bw->xnum * y + x].chfg & 0xF) || bw->bubble[bw->xnum * y + x].type != type) {
        return 0;
    }
    bw->bubble[bw->xnum * y + x].chfg |= 1;
    putbw(bw);
    result = 1;

    if ((y + field->dlevel) & 1) {
        if (x) {
            result += checkBubbleChain0(field, bw, x - 1, y, type);
        }
        if (x != bw->xnum - 1) {
            result += checkBubbleChain0(field, bw, x + 1, y, type);
        }
        if (x && y) {
            result += checkBubbleChain0(field, bw, x - 1, y - 1, type);
        }
        if (x != bw->xnum - 1 && y) {
            result += checkBubbleChain0(field, bw, x, y - 1, type);
        }
        if (x && y != bw->ynum - 1) {
            result += checkBubbleChain0(field, bw, x - 1, y + 1, type);
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1) {
            result += checkBubbleChain0(field, bw, x, y + 1, type);
        }
    } else {
        if (x) {
            result += checkBubbleChain0(field, bw, x - 1, y, type);
        }
        if (x != bw->xnum - 2) {
            result += checkBubbleChain0(field, bw, x + 1, y, type);
        }
        if (y) {
            result += checkBubbleChain0(field, bw, x, y - 1, type);
        }
        if (y) {
            result += checkBubbleChain0(field, bw, x + 1, y - 1, type);
        }
        if (y != bw->ynum - 1) {
            result += checkBubbleChain0(field, bw, x, y + 1, type);
        }
        if (y != bw->ynum - 1) {
            result += checkBubbleChain0(field, bw, x + 1, y + 1, type);
        }
    }
    return result;
}

/*
================
checkSolidChain0

Marks all bubbles that hang together with the one at (x, y).
================
*/
void checkSolidChain0(FIELD *field, BUBBLEWORK *bw, int x, int y, int fakeFg)
{
    int id = x + bw->xnum * y;

    if ((bw->bubble[id].chfg & 0xF) || (fakeFg == 0 && (bubbleQualTbl[bw->bubble[id].type].flag[0] & 0xF0000))) {
        return;
    }
    bw->bubble[id].chfg |= 2;
    putbw(bw);
    if ((y + field->dlevel) & 1) {
        if (x) {
            checkSolidChain0(field, bw, x - 1, y, 0);
        }
        if (x != bw->xnum - 1) {
            checkSolidChain0(field, bw, x + 1, y, 0);
        }
        if (x && y) {
            checkSolidChain0(field, bw, x - 1, y - 1, 0);
        }
        if (x != bw->xnum - 1 && y) {
            checkSolidChain0(field, bw, x, y - 1, 0);
        }
        if (x && y != bw->ynum - 1) {
            checkSolidChain0(field, bw, x - 1, y + 1, 0);
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1) {
            checkSolidChain0(field, bw, x, y + 1, 0);
        }
    } else {
        if (x) {
            checkSolidChain0(field, bw, x - 1, y, 0);
        }
        if (x != bw->xnum - 2) {
            checkSolidChain0(field, bw, x + 1, y, 0);
        }
        if (y) {
            checkSolidChain0(field, bw, x, y - 1, 0);
        }
        if (y) {
            checkSolidChain0(field, bw, x + 1, y - 1, 0);
        }
        if (y != bw->ynum - 1) {
            checkSolidChain0(field, bw, x, y + 1, 0);
        }
        if (y != bw->ynum - 1) {
            checkSolidChain0(field, bw, x + 1, y + 1, 0);
        }
    }
}

/*
================
checkBubbleEmpty0

Collects the colours that a shot can reach.
================
*/
void checkBubbleEmpty0(FIELD *field, BUBBLEWORK *bw, int x, int y, int *result)
{
    int i;    // unused in the original as well
    int id = x + bw->xnum * y;
    int base_x = bw->field->baseXp;
    int base_y = bw->field->baseYp;
    BUBBLE *bp;    // unused in the original as well

    if (!(y && !(bw->bubble[id].chfg & 0xF))) {
        return;
    }

    if (gameStatus.mode == HITORI_DE_PUZZLE && gameStatus.htype != -1
            && (field->HFwork[x * 2 + 1 - ((y + field->dlevel) & 1) + y * field->xnum * 2]
            || field->HFwork[x * 2 + 1 - ((y + field->dlevel) & 1) + y * field->xnum * 2 + 1])) {
        return;
    }

    if (bw->bubble[id].type != BT_NONE) {
        if (bw->bubble[id].type < BT_SBLACK) {
            *result |= 1 << bw->bubble[id].type;
        } else if (bw->bubble[id].type >= BT_EBLACK && bw->bubble[id].type < BT_STAR) {
            *result |= 1 << (bw->bubble[id].type - BT_EBLACK);
        }
        return;
    }

    bw->bubble[id].chfg |= 1;
    putbw(bw);

    if ((y + field->dlevel) & 1) {
        if (x) {
            checkBubbleEmpty0(field, bw, x - 1, y, result);
        }
        if (x != bw->xnum - 1) {
            checkBubbleEmpty0(field, bw, x + 1, y, result);
        }
        if (x && y) {
            checkBubbleEmpty0(field, bw, x - 1, y - 1, result);
        }
        if (x != bw->xnum - 1 && y) {
            checkBubbleEmpty0(field, bw, x, y - 1, result);
        }
        if (x && y != bw->ynum - 1) {
            checkBubbleEmpty0(field, bw, x - 1, y + 1, result);
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1) {
            checkBubbleEmpty0(field, bw, x, y + 1, result);
        }
    } else {
        if (x) {
            checkBubbleEmpty0(field, bw, x - 1, y, result);
        }
        if (x != bw->xnum - 2) {
            checkBubbleEmpty0(field, bw, x + 1, y, result);
        }
        if (y) {
            checkBubbleEmpty0(field, bw, x, y - 1, result);
        }
        if (y) {
            checkBubbleEmpty0(field, bw, x + 1, y - 1, result);
        }
        if (y != bw->ynum - 1) {
            checkBubbleEmpty0(field, bw, x, y + 1, result);
        }
        if (y != bw->ynum - 1) {
            checkBubbleEmpty0(field, bw, x + 1, y + 1, result);
        }
    }
}

/*
================
checkChainReactionSub

guess: finds such a place.
================
*/
int checkChainReactionSub(FIELD *field, BUBBLEWORK *bw, CCRWORK *cw)
{
    int i;
    int result_q;
    BUBBLE *bp;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        bp->chfg = 0;
    }
    result_q = 0;
    checkChainReactionSub0(field, bw, field->xnum / 2, field->ynum - 1, &result_q, cw);

    return result_q;
}

/*
================
checkChainReactionSub0
================
*/
void checkChainReactionSub0(FIELD *field, BUBBLEWORK *bw, int x, int y, int *result_q, CCRWORK *cw)
{
    int i;    // unused in the original as well
    int id = x + bw->xnum * y;
    int base_x = bw->field->baseXp;
    int base_y = bw->field->baseYp;
    BUBBLE *bp = &bw->bubble[id];

    if (!(y && bp->chfg == 0)) {
        return;
    }

    if (gameStatus.mode == HITORI_DE_PUZZLE && gameStatus.htype != -1
            && (field->HFwork[x * 2 + 1 - ((y + field->dlevel) & 1) + y * field->xnum * 2]
            || field->HFwork[x * 2 + 1 - ((y + field->dlevel) & 1) + y * field->xnum * 2 + 1])) {
        return;
    }

    if (bp->type != BT_NONE) {
        int group = bubbleQualTbl[bp->type].flag[0] & 0xF0;

        if (group == 16 || group == 64) {
            int num;

            if (*result_q == 32) {
                // nothing under this test in the release
            } else {
                cw = &cw[*result_q];
                cw->id = id;
                cw->type = group == 16 ? bp->type : bp->type - BT_EBLACK;
                cw->tid = -1;

                num = checkChainReactionSub1(field, bw, x, y, bp->type, cw);
                if (num >= 2) {
                    (*result_q)++;
                } else {
                    // nothing under this test in the release
                }
            }

            return;
        }

        return;
    }

    bp->chfg = 1;

    if ((y + field->dlevel) & 1) {
        if (x) {
            checkChainReactionSub0(field, bw, x - 1, y, result_q, cw);
        }
        if (x != bw->xnum - 1) {
            checkChainReactionSub0(field, bw, x + 1, y, result_q, cw);
        }
        if (x && y) {
            checkChainReactionSub0(field, bw, x - 1, y - 1, result_q, cw);
        }
        if (x != bw->xnum - 1 && y) {
            checkChainReactionSub0(field, bw, x, y - 1, result_q, cw);
        }
        if (x && y != bw->ynum - 1) {
            checkChainReactionSub0(field, bw, x - 1, y + 1, result_q, cw);
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1) {
            checkChainReactionSub0(field, bw, x, y + 1, result_q, cw);
        }
    } else {
        if (x) {
            checkChainReactionSub0(field, bw, x - 1, y, result_q, cw);
        }
        if (x != bw->xnum - 2) {
            checkChainReactionSub0(field, bw, x + 1, y, result_q, cw);
        }
        if (y) {
            checkChainReactionSub0(field, bw, x, y - 1, result_q, cw);
        }
        if (y) {
            checkChainReactionSub0(field, bw, x + 1, y - 1, result_q, cw);
        }
        if (y != bw->ynum - 1) {
            checkChainReactionSub0(field, bw, x, y + 1, result_q, cw);
        }
        if (y != bw->ynum - 1) {
            checkChainReactionSub0(field, bw, x + 1, y + 1, result_q, cw);
        }
    }
}

/*
================
checkChainReactionSub1
================
*/
int checkChainReactionSub1(FIELD *field, BUBBLEWORK *bw, int x, int y, int type, CCRWORK *cw)
{
    int i;    // unused in the original as well
    int id = x + bw->xnum * y;
    BUBBLE *bp = &bw->bubble[id];
    int aroundEmptyID;
    int result;

    result = 0;

    if (bp->chfg || bp->type != type) {
        return result;
    }
    bw->bubble[bw->xnum * y + x].chfg |= 1;
    result++;

    if (cw->id < id) {
        cw->id = id;
    }

    aroundEmptyID = calcAroundEmptyID(field, bw, x, y);
    if (cw->tid < aroundEmptyID) {
        cw->tid = aroundEmptyID;
    }

    if ((y + field->dlevel) & 1) {
        if (x) {
            result += checkChainReactionSub1(field, bw, x - 1, y, type, cw);
        }
        if (x != bw->xnum - 1) {
            result += checkChainReactionSub1(field, bw, x + 1, y, type, cw);
        }
        if (x && y) {
            result += checkChainReactionSub1(field, bw, x - 1, y - 1, type, cw);
        }
        if (x != bw->xnum - 1 && y) {
            result += checkChainReactionSub1(field, bw, x, y - 1, type, cw);
        }
        if (x && y != bw->ynum - 1) {
            result += checkChainReactionSub1(field, bw, x - 1, y + 1, type, cw);
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1) {
            result += checkChainReactionSub1(field, bw, x, y + 1, type, cw);
        }
    } else {
        if (x) {
            result += checkChainReactionSub1(field, bw, x - 1, y, type, cw);
        }
        if (x != bw->xnum - 2) {
            result += checkChainReactionSub1(field, bw, x + 1, y, type, cw);
        }
        if (y) {
            result += checkChainReactionSub1(field, bw, x, y - 1, type, cw);
        }
        if (y) {
            result += checkChainReactionSub1(field, bw, x + 1, y - 1, type, cw);
        }
        if (y != bw->ynum - 1) {
            result += checkChainReactionSub1(field, bw, x, y + 1, type, cw);
        }
        if (y != bw->ynum - 1) {
            result += checkChainReactionSub1(field, bw, x + 1, y + 1, type, cw);
        }
    }
    return result;
}

/*
================
calcAroundEmptyID

The last free place beside (x, y), or -1.
================
*/
int calcAroundEmptyID(FIELD *field, BUBBLEWORK *bw, int x, int y)
{
    int tid;
    int ttid;
    BUBBLE *bp;

    bp = &bw->bubble[bw->xnum * y + x];

    tid = -1;

    if ((y + field->dlevel) & 1) {
        if (x && bp[-1].type == BT_NONE && (ttid = x - 1 + bw->xnum * y) > tid) {
            tid = ttid;
        }
        if (x != bw->xnum - 1 && bp[1].type == BT_NONE && (ttid = x + 1 + bw->xnum * y) > tid) {
            tid = ttid;
        }
        if (x && y && bp[-bw->xnum - 1].type == BT_NONE && (ttid = x - 1 + bw->xnum * (y - 1)) > tid) {
            tid = ttid;
        }
        if (x != bw->xnum - 1 && y && bp[-bw->xnum].type == BT_NONE && (ttid = bw->xnum * (y - 1) + x) > tid) {
            tid = ttid;
        }
        if (x && y != bw->ynum - 1 && bp[bw->xnum - 1].type == BT_NONE && (ttid = x - 1 + bw->xnum * (y + 1)) > tid) {
            tid = ttid;
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1 && bp[bw->xnum].type == BT_NONE
                && (ttid = bw->xnum * (y + 1) + x) > tid) {
            tid = ttid;
        }
    } else {
        if (x && bp[-1].type == BT_NONE && (ttid = x - 1 + bw->xnum * y) > tid) {
            tid = ttid;
        }
        if (x != bw->xnum - 2 && bp[1].type == BT_NONE && (ttid = x + 1 + bw->xnum * y) > tid) {
            tid = ttid;
        }
        if (y && bp[-bw->xnum].type == BT_NONE && (ttid = bw->xnum * (y - 1) + x) > tid) {
            tid = ttid;
        }
        if (y && bp[-bw->xnum + 1].type == BT_NONE && (ttid = x + 1 + bw->xnum * (y - 1)) > tid) {
            tid = ttid;
        }
        if (y != bw->ynum - 1 && bp[bw->xnum].type == BT_NONE && (ttid = bw->xnum * (y + 1) + x) > tid) {
            tid = ttid;
        }
        if (y != bw->ynum - 1 && bp[bw->xnum + 1].type == BT_NONE && (ttid = x + 1 + bw->xnum * (y + 1)) > tid) {
            tid = ttid;
        }
    }
    return tid;
}

/*
================
checkSolidAlone

Whether something hangs beside (x, y).
================
*/
int checkSolidAlone(FIELD *field, BUBBLEWORK *bw, int x, int y)
{
    int result;
    BUBBLE *bp = &bw->bubble[bw->xnum * y + x];

    result = 0;

    if ((y + field->dlevel) & 1) {
        if (x && (bubbleQualTbl[bp[-1].type].flag[0] & 0xF)) {
            result = 1;
        }
        if (x != bw->xnum - 1 && (bubbleQualTbl[bp[1].type].flag[0] & 0xF)) {
            result = 1;
        }
        if (x && y && (bubbleQualTbl[bp[-bw->xnum - 1].type].flag[0] & 0xF)) {
            result = 1;
        }
        if (x != bw->xnum - 1 && y && (bubbleQualTbl[bp[-bw->xnum].type].flag[0] & 0xF)) {
            result = 1;
        }
        if (x && y != bw->ynum - 1 && (bubbleQualTbl[bp[bw->xnum - 1].type].flag[0] & 0xF)) {
            result = 1;
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1 && (bubbleQualTbl[bp[bw->xnum].type].flag[0] & 0xF)) {
            result = 1;
        }
    } else {
        if (x && (bubbleQualTbl[bp[-1].type].flag[0] & 0xF)) {
            result = 1;
        }
        if (x != bw->xnum - 2 && (bubbleQualTbl[bp[1].type].flag[0] & 0xF)) {
            result = 1;
        }
        if (y && (bubbleQualTbl[bp[-bw->xnum].type].flag[0] & 0xF)) {
            result = 1;
        }
        if (y && (bubbleQualTbl[bp[-bw->xnum + 1].type].flag[0] & 0xF)) {
            result = 1;
        }
        if (y != bw->ynum - 1 && (bubbleQualTbl[bp[bw->xnum].type].flag[0] & 0xF)) {
            result = 1;
        }
        if (y != bw->ynum - 1 && (bubbleQualTbl[bp[bw->xnum + 1].type].flag[0] & 0xF)) {
            result = 1;
        }
    }
    return result;
}

/*
================
checkSolidAlone0
================
*/
void checkSolidAlone0(FIELD *field, BUBBLEWORK *bw, int x, int y)
{
    int id = x + bw->xnum * y;
    BUBBLE *bp = &bw->bubble[id];

    if (bp->chfg) {
        return;
    }
    if (bp->type != BT_SITEN && bp->type != BT_OJAMA && !(bubbleQualTbl[bp->type].flag[0] & 0xF)) {
        return;
    }
    putbw(bw);
    bp->chfg = 1;

    if ((y + field->dlevel) & 1) {
        if (x) {
            checkSolidAlone0(field, bw, x - 1, y);
        }
        if (x != bw->xnum - 1) {
            checkSolidAlone0(field, bw, x + 1, y);
        }
        if (x && y) {
            checkSolidAlone0(field, bw, x - 1, y - 1);
        }
        if (x != bw->xnum - 1 && y) {
            checkSolidAlone0(field, bw, x, y - 1);
        }
        if (x && y != bw->ynum - 1) {
            checkSolidAlone0(field, bw, x - 1, y + 1);
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1) {
            checkSolidAlone0(field, bw, x, y + 1);
        }
    } else {
        if (x) {
            checkSolidAlone0(field, bw, x - 1, y);
        }
        if (x != bw->xnum - 2) {
            checkSolidAlone0(field, bw, x + 1, y);
        }
        if (y) {
            checkSolidAlone0(field, bw, x, y - 1);
        }
        if (y) {
            checkSolidAlone0(field, bw, x + 1, y - 1);
        }
        if (y != bw->ynum - 1) {
            checkSolidAlone0(field, bw, x, y + 1);
        }
        if (y != bw->ynum - 1) {
            checkSolidAlone0(field, bw, x + 1, y + 1);
        }
    }
}

/*
================
checkBubbleShotStar

A star that was shot bursts with all bubbles of the colour that it hit.
================
*/
void checkBubbleShotStar(FIELD *field, BUBBLEWORK *bw)
{
    // RULE-EXCEPTION: R35, some bodies here have no braces: with them sxy and the r of SE_ON share their places on the
    // stack in
    // another way
    int i;
    int x;
    int y;
    int chainNum;    // unused in the original as well
    int id;
    int tid;
    int base_x;
    int base_y;
    int fallTiming;
    int lineFallTiming;
    int fallNum;
    int fallen;
    BUBBLE *bp;
    sXY raySxy[2];

    id = field->chainX + bw->xnum * field->chainY;
    tid = field->targetX + bw->xnum * field->targetY;
    base_x = bw->field->baseXp;
    base_y = bw->field->baseYp;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        bp->chfg = 0;
    }

    bw->bubble[id].chfg |= 1;
    putbw(bw);

    if ((bubbleQualTbl[bw->bubble[tid].type].flag[0] & 0xF0) == 0x10) {
        raySxy[0].x = (bw->bubble[tid].xp + base_x) >> 4;
        raySxy[0].y = (bw->bubble[tid].yp + base_y) >> 4;
        for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
            if (bp->type == bw->bubble[tid].type) {
                bp->chfg |= 1;
                putbw(bw);
                raySxy[1].x = (bp->xp + base_x) >> 4;
                raySxy[1].y = (bp->yp + base_y) >> 4;
                startBRay(raySxy, &raySxy[1]);
            }
        }
    }
    if (gameStatus.mode) {
        for (i = 0; i < bw->xnum - 1; i++) {
            checkSolidChain0(field, bw, i, 0, 1);
        }
    }
    for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
        for (x = 0; x < bw->xnum; x++, bp++) {
            if (bp->type == BT_SITEN) {
                checkSolidChain0(field, bw, x, y, 0);
            }
        }
    }
    {
        int maxID = bw->num - 1;

        for (i = bw->num - 1, bp = &bw->bubble[i]; i >= 0; i--, bp--) {
            if (bp->type != BT_NONE && !(bp->chfg & 0xF)) {
                maxID = i;
                break;
            }
        }

        lineFallTiming = fallNum = fallen = 0;

        for (y = bw->ynum - 1; y >= 0; y--) {
            int falled = 0;

            fallTiming = lineFallTiming;

            for (x = 0; x < bw->xnum; x++) {
                sXY sxy;

                bp = &bw->bubble[bw->xnum * y + x];

                if (bubbleQualTbl[bp->type].flag[0] & 0xF0000) {
                    continue;
                }
                switch (bp->chfg & 0xF) {
                case 0:
                    fallen += fallBubble(field, bp, fallTiming);
                    fallNum++;
                    fallTiming++;
                    falled++;
                    break;
                case 1:
                    sxy.x = (bp->xp + base_x) >> 4;
                    sxy.y = (bp->yp + base_y) >> 4;
                    if (bp->type != BT_STAR) {
                        startEffect(BEtbl[bp->type][0], &sxy);
                        startEffect(BEtbl[bp->type][1], &sxy);
                        startEffect(BECtbl[bp->type], &sxy);
                        startEffect(23, &sxy);
                        addScore(&pl[field->id], 1);
                        SE_ON(SE_FALL_1);
                    }
                    bp->type = BT_NONE;
                    break;
                }
            }

            if (falled) {
                lineFallTiming += bw->xnum / 2;
            }
        }
        if (fallen)
            SE_ON(SE_FALL_2);

        if (gameStatus.mode && fallNum) {
            addDamage(pl[field->id].op,
                    (fallNum * attackConstTbl[pl[field->id].type] - 12288) * pl[field->id].op->hdc / 4096);
        }
        if (fallNum) {
            addFallScore(&pl[field->id], fallNum, 0);
        }
        attackPlayerAction(&pl[field->id], fallNum);

        if (fallNum == 0) {
            // nothing under this test in the release
        } else if (fallNum < 4)
            SE_ON(SE_POINT1);
        else if (fallNum < 7)
            SE_ON(SE_POINT2);
        else if (fallNum < 10)
            SE_ON(SE_POINT3);
        else
            SE_ON(SE_POINT4);
    }
    SE_ON(SE_STAR_BUBBLE);

    checkBubbleSolid(field, bw);

    bw->field->chainEndFg0 = 1;
}

/*
================
newShotMBubble
================
*/
void newShotMBubble(FIELD *field, int type, int xp, int yp, int deg)
{
    MBUBBLEWORK *mbw = &field->mbw;
    MBUBBLE *mb;

    mb = allocMBubble(mbw);
    if (!mb) {
        return;
    }
    newShotMBubble0(field, mb, type, xp, yp, deg);

    if (type == BT_LASER) {
        field->balling = 1;
    }
}

/*
================
newShotMBubble0
================
*/
void newShotMBubble0(FIELD *field, MBUBBLE *mb, int type, int xp, int yp, int deg)
{
    mb->field = field;

    mb->stat = MBS_GO;
    mb->xp = mb->xq = xp;
    mb->yp = mb->yq = yp;
    mb->deg = deg;
    mb->clock = 0;
    mb->speed = 160;

    initBubble(&mb->bubble, field, 0, 0, type);
}

/*
================
newFallMBubble
================
*/
void newFallMBubble(FIELD *field, BUBBLE *bp, int gap)
{
    MBUBBLEWORK *mbw = &field->mbw;
    MBUBBLE *mb;

    mb = allocMBubble(mbw);
    if (!mb) {
        return;
    }
    newFallMBubble0(field, mb, bp, gap);
}

/*
================
newFallMBubble0
================
*/
void newFallMBubble0(FIELD *field, MBUBBLE *mb, BUBBLE *bp, int gap)
{
    mb->field = field;

    mb->stat = MBS_FALL;
    mb->xp = mb->xq = bp->xp;
    mb->yp = mb->yq = bp->yp;
    mb->xs = 0;
    mb->ys = 0;
    mb->clock = 0;
    mb->gap = gap;
    mb->fallWaitFg = 1;

    if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) == 0x30) {
        mb->bubble = *bp;
    } else {
        initBubble(&mb->bubble, field, 0, 0, bp->type);
    }
}

/*
================
newMirageMBubble
================
*/
void newMirageMBubble(FIELD *field, BUBBLE *bp)
{
    MBUBBLEWORK *mbw = &field->mbw;
    MBUBBLE *mb;

    mb = allocMBubble(mbw);
    if (!mb) {
        return;
    }
    newMirageMBubble0(field, mb, bp);
}

/*
================
newMirageMBubble0
================
*/
void newMirageMBubble0(FIELD *field, MBUBBLE *mb, BUBBLE *bp)
{
    mb->field = field;

    mb->stat = MBS_MIRAGE;
    mb->xp = mb->xq = bp->xp;
    mb->yp = mb->yq = bp->yp;
    mb->clock = 0;

    initBubble(&mb->bubble, field, 0, 0, bp->type);
}

/*
================
newREraseMBubble
================
*/
void newREraseMBubble(FIELD *field, BUBBLE *bp)
{
    MBUBBLEWORK *mbw = &field->mbw;
    MBUBBLE *mb;

    mb = allocMBubble(mbw);
    if (!mb) {
        return;
    }
    newREraseMBubble0(field, mb, bp);
}

/*
================
newREraseMBubble0
================
*/
void newREraseMBubble0(FIELD *field, MBUBBLE *mb, BUBBLE *bp)
{
    mb->field = field;

    mb->stat = MBS_RERASE;
    mb->xp = mb->xq = bp->xp;
    mb->yp = mb->yq = bp->yp;
    mb->clock = 0;

    initBubble(&mb->bubble, field, 0, 0, bp->type);
}

/*
================
newExplMBubble
================
*/
void newExplMBubble(FIELD *field, int type, int xp, int yp)
{
    MBUBBLEWORK *mbw = &field->mbw;
    MBUBBLE *mb;

    mb = allocMBubble(mbw);
    if (!mb) {
        return;
    }
    newExplMBubble0(field, mb, type, xp, yp);
}

/*
================
newExplMBubble0
================
*/
void newExplMBubble0(FIELD *field, MBUBBLE *mb, int type, int xp, int yp)
{
    mb->field = field;

    mb->stat = MBS_EXPL;
    mb->xp = mb->xq = xp;
    mb->yp = mb->yq = yp;
    mb->xs = 0;
    mb->ys = 80;
    mb->clock = 0;

    initBubble(&mb->bubble, field, 0, 0, type);
}

/*
================
newCdeathMBubble
================
*/
void newCdeathMBubble(FIELD *field, int xp, int yp, int bcid)
{
    MBUBBLEWORK *mbw = &field->mbw;
    MBUBBLE *mb;

    mb = allocMBubble(mbw);
    if (!mb) {
        return;
    }
    newCdeathMBubble0(field, mb, xp, yp, bcid);
}

/*
================
newCdeathMBubble0
================
*/
void newCdeathMBubble0(FIELD *field, MBUBBLE *mb, int xp, int yp, int bcid)
{
    mb->field = field;

    mb->stat = MBS_CDEATH;
    mb->xp = mb->xq = xp;
    mb->yp = mb->yq = yp;
    mb->clock = 0;
    mb->bubble.bigChackID = bcid;
}

/*
================
newAttackMBubble
================
*/
void newAttackMBubble(FIELD *field, int x, int type)
{
    MBUBBLEWORK *mbw = &field->mbw;
    MBUBBLE *mb;

    mb = allocMBubble(mbw);
    if (!mb) {
        return;
    }
    newAttackMBubble0(field, mb, x, type);
}

/*
================
newAttackMBubble0
================
*/
void newAttackMBubble0(FIELD *field, MBUBBLE *mb, int x, int type)
{
    int y;

    mb->field = field;

    mb->stat = MBS_ATTACK;
    mb->x = x;

    for (y = field->bw.ynum - 1; y > 0; y--) {
        BUBBLE *bp = &field->bw.bubble[field->bw.xnum * y + x];

        if (bp->type != BT_NONE) {
            break;
        }
    }
    mb->y = y + 1;
    mb->yp = 7296;

    initBubble(&mb->bubble, field, 0, 0, type);

    mb->bubble.zr[0] = 0x110000;
    mb->bubble.zr[1] = 0xD0000;
}

/*
================
newTearMBubble
================
*/
void newTearMBubble(FIELD *field, BUBBLE *bp)
{
    MBUBBLEWORK *mbw = &field->mbw;
    MBUBBLE *mb;

    mb = allocMBubble(mbw);
    if (!mb) {
        return;
    }
    newTearMBubble0(field, mb, bp);
}

/*
================
newTearMBubble0
================
*/
void newTearMBubble0(FIELD *field, MBUBBLE *mb, BUBBLE *bp)
{
    mb->field = field;

    mb->stat = MBS_FALL;
    mb->xp = mb->xq = bp->xp;
    mb->yp = mb->yq = bp->yp;
    mb->xs = 0;
    mb->ys = 0;
    mb->clock = 0;
    mb->fallWaitFg = 0;
    mb->bubble = *bp;
}

/*
================
allocMBubble

A free entry for a moving bubble.
================
*/
MBUBBLE *allocMBubble(MBUBBLEWORK *mbw)
{
    int i;
    MBUBBLE *mb;

    for (i = 0, mb = mbw->mbubble; i < 128; i++, mb++) {
        if (mb->stat == MBS_NONE) {
            return mb;
        }
    }
    return NULL;
}

/*
================
dispOneBubble
================
*/
void dispOneBubble(BUBBLE *bp, FIELD *field, int xp, int yp, int zp)
{
    dispOneBubble0(bp, field, xp, yp, zp, mainOTP, 128, 0);
}

/*
================
dispOneBubbleInNow
================
*/
void dispOneBubbleInNow(BUBBLE *bp, FIELD *field, int xp, int yp, int zp)
{
    dispOneBubble0(bp, field, xp, yp, zp, mainOTP, 128, 1);
}

/*
================
dispOneBubbleWithLaser
================
*/
void dispOneBubbleWithLaser(BUBBLE *bp, FIELD *field, int xp, int yp, int zp, int deg, int zp2)
{
    dispOneBubble(bp, field, xp, yp, zp);

    if (bp->type == BT_LASER) {
        short *ldt = laserUVDt[(bp->laserClock / 2) & 0xF];

        if (*ldt) {
            ttKRSPRITE *rspr = bp->rspr;
            ttTIM2_ENV *env = &bp->env[1];

            rspr->xSize = (bp->zr[0] * 32) >> 16;
            rspr->ySize = (bp->zr[1] * 32) >> 16;
            rspr->prim = 0;
            rspr->alpha = 128;
            rspr->u0 = ldt[1];
            rspr->v0 = ldt[2];
            rspr->u1 = ldt[3];
            rspr->v1 = ldt[4];

            ttMakeTIM2Env(ballRc[Rom_c_tim_bkant01_tm2].w, env);
            setDefaultEnv(mainOTP);
            ttPutKRSprite(mainOTP, rspr, field->baseXp + xp, field->baseYp + yp, zp2, deg, (rspr->xSize / 2),
                    (rspr->ySize / 2), env);
        }

        bp->laserClock++;
    }
}

/*
================
dispOneBubble0
================
*/
void dispOneBubble0(BUBBLE *bp, FIELD *field, int xp, int yp, int zp, ttOT *otP, int alpha, int nowfg)
{
    ttKSPRITE *spr = bp->spr;
    ttTIM2_ENV *env = bp->env;
    BubbleDetailTbl *btbl = bubbleDetailTbl[gameStatus.ballSet];

    if (bubbleQualTbl[bp->type].flag[0] & 0xF0000) {
        printf("cannot display BT_NONE!\n");
    } else {
        spr->xSize = (btbl[bp->type].dispXSize * bp->zr[0]) >> 16;
        spr->ySize = (btbl[bp->type].dispYSize * bp->zr[1]) >> 16;
        spr->prim = 0;
        spr->alpha = alpha;

        if (bp->leftAnmCnt == -2) {
            bp->dataCtr = 0;
            bp->leftAnmCnt = nowfg ? nb[bp->dataCtr].dispCount : btbl[bp->type].dt[bp->dataCtr].dispCount;
        }

        if (bp->leftAnmCnt <= 0) {
            bp->dataCtr++;
            if (bp->dataCtr >= btbl[bp->type].maxAnmCnt) {
                bp->dataCtr = 0;
            }
            bp->leftAnmCnt = (nowfg ? nb[bp->dataCtr].dispCount : btbl[bp->type].dt[bp->dataCtr].dispCount) - 1;
        } else {
            bp->leftAnmCnt--;
        }

        spr->u0 = ((nowfg ? nb[bp->dataCtr].u1 : btbl[bp->type].dt[bp->dataCtr].u1) << 4);
        spr->v0 = ((nowfg ? nb[bp->dataCtr].v1 : btbl[bp->type].dt[bp->dataCtr].v1) << 4);
        spr->u1 = ((nowfg ? nb[bp->dataCtr].u2 : btbl[bp->type].dt[bp->dataCtr].u2) << 4);
        spr->v1 = ((nowfg ? nb[bp->dataCtr].v2 : btbl[bp->type].dt[bp->dataCtr].v2) << 4);

        if (field) {
            xp += field->baseXp;
            yp += field->baseYp;
        }

        if (otP == mainOTP) {
            setDefaultEnv(mainOTP);
            if (btbl[bp->type].rom >= 0) {
                ttMakeTIM2Env(ballRc[btbl[bp->type].rom].w, env);
            } else {
                ttMakeTIM2Env(ballRc[btbl[bp->type].dt[bp->dataCtr].rom].w, env);
            }
            ttPutKSprite(otP, spr, xp - spr->xSize / 2, yp - spr->ySize / 2, zp, env);
        } else if (otP == shadeOTP) {
            int prims;

            prims = setDefaultEnv(shadeOTP);
            if (btbl[bp->type].rom >= 0) {
                ttMakeTIM2Env(ballRc[btbl[bp->type].rom].w, env);
            } else {
                ttMakeTIM2Env(ballRc[btbl[bp->type].dt[bp->dataCtr].rom].w, env);
            }
            env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
            prims += ttPutKSprite(otP, spr, xp - spr->xSize / 2, yp - spr->ySize / 2, zp, env);
            ttAdd2OTZ(shadeOTZP, zp, prims);
        }
    }
}

/*
================
dispOneReflectBlock
================
*/
void dispOneReflectBlock(BUBBLE *bp, FIELD *field, int xp, int yp, int zp)
{
    int i;
    int prims;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;
    SEMI_TRANS_ENV *semi;

    spr = bp->spr;
    env = bp->env;
    semi = bp->semi;

    xp += field->baseXp;
    yp += field->baseYp;

    setDefaultEnv(mainOTP);
    ttMakeTIM2Env(ballRc[Rom_c_tim_hblock00_tm2].w, env);

    for (i = 0; i < 4; i++) {
        int rtype = bp->reflectBlockType[i] - 1;

        if (rtype < 0) {
            continue;
        }
        spr->xSize = 256;
        spr->ySize = 216;
        spr->prim = 0;
        spr->alpha = 128;

        spr->u0 = rbdt[rtype].u0;
        spr->v0 = rbdt[rtype].v0;
        spr->u1 = rbdt[rtype].u1;
        spr->v1 = rbdt[rtype].v1;

        ttPutKSprite(mainOTP, spr, xp - 256 + (i & 1) * 256, yp - 216 + i / 2 * 216, zp, env);

        spr++;
    }

    env++;
    ttMakeTIM2Env(ballRc[Rom_c_tim_hblock01_tm2].w, env);
    env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    prims = setSemiTrans(shadeOTP, semi, SEMI_CROSS);

    for (i = 0; i < 4; i++) {
        if (bp->reflectClock[i] != -1) {
            if (bp->reflectClock[i] < 24) {
                int rtype = (bp->reflectClock[i] / 3);

                spr->xSize = 256;
                spr->ySize = 216;
                spr->prim = 0;
                spr->alpha = 128;

                spr->u0 = rrdt[rtype].u0;
                spr->v0 = rrdt[rtype].v0;
                spr->u1 = rrdt[rtype].u1;
                spr->v1 = rrdt[rtype].v1;

                prims += ttPutKSprite(shadeOTP, spr, xp - 256 + (i & 1) * 256, yp - 216 + i / 2 * 216, zp, env);

                if (bp->reflectClock[i] == 0) {
                    SE_ON(SE_REFLECT_BLOCK);
                }
                spr++;
                bp->reflectClock[i]++;
            }
        }
    }

    ttAdd2OTZ(shadeOTZP, zp, prims);
}

static const unsigned short dpdt[][2] = {
    { 704, 704 },
    { 768, 768 },
    { 832, 832 },
    { 896, 896 },
    { 960, 960 },
    { 1024, 1024 },
    { 976, 896 },
    { 928, 768 },
    { 880, 640 },
    { 832, 512 },
    { 880, 640 },
    { 928, 768 },
    { 976, 896 },
    { 1024, 1024 },
    { 896, 976 },
    { 768, 928 },
    { 640, 880 },
    { 512, 832 },
    { 640, 880 },
    { 768, 928 },
    { 896, 976 },
    { 1024, 1024 },
    { 976, 896 },
    { 928, 768 },
    { 880, 640 },
    { 832, 512 },
    { 880, 640 },
    { 928, 768 },
    { 976, 896 },
    { 1024, 1024 },
    { 896, 976 },
    { 768, 928 },
    { 640, 880 },
    { 512, 832 },
    { 640, 880 },
    { 768, 928 },
    { 896, 976 },
    { 1024, 1024 },
    { 976, 896 },
    { 928, 768 },
    { 880, 640 },
    { 832, 512 },
    { 880, 640 },
    { 928, 768 },
    { 976, 896 },
    { 1024, 1024 },
    { 896, 976 },
    { 768, 928 },
    { 640, 880 },
    { 512, 832 },
    { 640, 880 },
    { 768, 928 },
    { 896, 976 },
    { 1024, 1024 },
    { 960, 960 },
    { 896, 896 },
    { 832, 832 },
    { 768, 768 },
    { 704, 704 }
};

static const short dpUVdt[][4] = {
    { 1024, 0, 1280, 256 },
    { 1280, 0, 1536, 256 },
    { 1280, 256, 1536, 512 },
    { 1024, 256, 1280, 512 }
};

/*
================
dispOneDumper
================
*/
void dispOneDumper(BUBBLE *bp, FIELD *field, int xp, int yp, int zp)
{
    int i;    // unused in the original as well
    int prims;    // unused in the original as well
    int cl;
    int bowid;
    ttKSPRITE *spr;
    ttTIM2_ENV *env1;
    ttTIM2_ENV *env2;
    SEMI_TRANS_ENV *semi;

    cl = bp->reflectClock[0];

    spr = bp->spr;
    env1 = bp->env;
    env2 = &bp->env[1];
    semi = bp->semi;

    xp += field->baseXp;
    yp += field->baseYp;

    bowid = (bp->type - 39) * 2 + 1;

    setDefaultEnv(mainOTP);
    ttMakeTIM2Env(ballRc[Rom_c_tim_danpaa00_tm2].w, env1);
    ttMakeTIM2Env(ballRc[Rom_c_tim_danpab00_tm2].w, env2);
    PLURAL_CLUT(mainOTP, env2, bp->type - 38);

    if (cl < 0) {
        spr->xSize = 640;
        spr->ySize = 640;
        spr->prim = 0;
        spr->alpha = 128;
        spr->u0 = 512;
        spr->v0 = 0;
        spr->u1 = 1152;
        spr->v1 = 640;
        ttPutKSprite(mainOTP, spr, xp - spr->xSize / 2, yp - spr->ySize / 2, PRIO_DUMPER_BASE, env1);
        spr++;

        spr->xSize = 256;
        spr->ySize = 256;
        spr->prim = 0;
        spr->alpha = 128;
        spr->u0 = dpUVdt[bowid][0];
        spr->v0 = dpUVdt[bowid][1];
        spr->u1 = dpUVdt[bowid][2];
        spr->v1 = dpUVdt[bowid][3];
        ttPutKSprite(mainOTP, spr, xp - spr->xSize / 2, yp - spr->ySize / 2, PRIO_DUMPER_DIR, env2);
        spr++;
    } else {
        if (cl == 0) {
            SE_ON(SE_DUMPER_REFLECT);
        }
        spr->xSize = 640;
        spr->ySize = 640;
        spr->prim = 0;
        spr->alpha = 128;
        spr->u0 = 1152;
        spr->v0 = 0;
        spr->u1 = 1792;
        spr->v1 = 640;
        ttPutKSprite(mainOTP, spr, xp - spr->xSize / 2, yp - spr->ySize / 2, PRIO_DUMPER_BASE, env1);
        spr++;

        spr->xSize = dpdt[cl][0] >> 1;
        spr->ySize = dpdt[cl][1];
        spr->prim = 0;
        spr->alpha = 128;
        spr->u0 = 0;
        spr->v0 = 0;
        spr->u1 = 512;
        spr->v1 = 1024;
        ttPutKSprite(mainOTP, spr, xp - spr->xSize / 2 - spr->xSize / 2,
                yp - spr->ySize / 2, PRIO_DUMPER_SHAKER, env1);
        spr++;

        spr->xSize = dpdt[cl][0] >> 1;
        spr->ySize = dpdt[cl][1];
        spr->prim = 0;
        spr->alpha = 128;
        spr->u0 = 0;
        spr->v0 = 0;
        spr->u1 = 512;
        spr->v1 = 1024;
        ttPutKSprite2(mainOTP, spr, (spr->xSize / 2) + xp - spr->xSize / 2,
                yp - spr->ySize / 2, PRIO_DUMPER_SHAKER, env1, 1);
        spr++;

        if (cl & 2) {
            spr->xSize = 256;
            spr->ySize = 256;
            spr->prim = 0;
            spr->alpha = 128;
            spr->u0 = dpUVdt[bowid][0];
            spr->v0 = dpUVdt[bowid][1];
            spr->u1 = dpUVdt[bowid][2];
            spr->v1 = dpUVdt[bowid][3];
            ttPutKSprite(mainOTP, spr, xp - spr->xSize / 2, yp - spr->ySize / 2, PRIO_DUMPER_DIR, env2);
            spr++;
        }

        if ((++bp->reflectClock[0]) >= 59U) {
            bp->reflectClock[0] = -1;
        }
    }
}

int bigBubbleHpoPlus[] = {
    16, 32, 48, 64, 80, 96, 112, 128, 144, 160, 144, 128, 112, 96, 80, 64, 48, 32, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0
};

int bigBubbleHpoZero[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

int bigBubbleHpoMinus[] = {
    -16, -32, -48, -64, -80, -96, -112, -128, -144, -160, -144, -128, -112, -96, -80, -64, -48, -32, -16, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0
};

int bigBubbleVpoPlus[] =
        { 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 36, 32, 28, 24, 20, 16, 12, 8, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

int bigBubbleVpoZero[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

int bigBubbleVpoMinus[] = {
    -4, -8, -12, -16, -20, -24, -28, -32, -36, -40, -36, -32, -28, -24, -20, -16, -12, -8, -4, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0
};

int bigBubbleHsPlus[] = {
    97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 104, 102, 100, 98, 96, 94, 92, 90, 88, 86, 87, 88, 89, 90, 91,
    92, 93, 94, 95, 96
};

int bigBubbleHsMinus[] = {
    95, 94, 93, 92, 91, 90, 89, 88, 87, 86, 88, 90, 92, 94, 96, 98, 100, 102, 104, 106, 105, 104, 103, 102, 101,
    100, 99, 98, 97, 96
};

int bigBubbleVsPlus[] = {
    97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 104, 102, 100, 98, 96, 94, 92, 90, 88, 86, 87, 88, 89, 90, 91,
    92, 93, 94, 95, 96
};

int bigBubbleVsMinus[] = {
    95, 94, 93, 92, 91, 90, 89, 88, 87, 86, 88, 90, 92, 94, 96, 98, 100, 102, 104, 106, 105, 104, 103, 102, 101,
    100, 99, 98, 97, 96
};

static BigBubbleMoveIndex bigBubbleMoveIndex[] = {
    { bigBubbleHpoMinus, bigBubbleVpoZero, bigBubbleHsMinus, bigBubbleVsPlus },
    { bigBubbleHpoMinus, bigBubbleVpoMinus, bigBubbleHsMinus, bigBubbleVsPlus },
    { bigBubbleHpoZero, bigBubbleHpoMinus, bigBubbleHsPlus, bigBubbleVsMinus },
    { bigBubbleHpoPlus, bigBubbleVpoMinus, bigBubbleHsMinus, bigBubbleVsPlus },
    { bigBubbleHpoPlus, bigBubbleVpoZero, bigBubbleHsMinus, bigBubbleVsPlus },
    { bigBubbleHpoPlus, bigBubbleVpoPlus, bigBubbleHsMinus, bigBubbleVsPlus },
    { bigBubbleHpoZero, bigBubbleHpoPlus, bigBubbleHsPlus, bigBubbleVsMinus },
    { bigBubbleHpoMinus, bigBubbleVpoPlus, bigBubbleHsMinus, bigBubbleVsPlus }
};

static int bigBubbleRomTbl[] = { Rom_c_tim_bdekaa01_tm2, Rom_c_tim_bdekaa00_tm2, Rom_c_tim_bdekab00_tm2 };

static int bigBubbleClutOffsetDt[] = { 1, 2, 3, 4, 6, 7, 8, 5 };

/*
================
dispOneBigBubble
================
*/
void dispOneBigBubble(BUBBLE *bp, FIELD *field, int xp, int yp, int zp)
{
    int i;
    int prims;
    int chackID;
    BubbleDetailTbl *btbl;

    btbl = bubbleDetailTbl[gameStatus.ballSet];

    if (field) {
        xp += field->baseXp;
        yp += field->baseYp;
    }

    if (bp->bigPoyoTrig) {
        bp->bigPoyoTrig = 0;
        bp->bigPoyoing = 1;
        bp->bigPoyoClock = 0;
        bp->bigPoyoID = ((bp->bigPoyoDeg + 0x90000) & 0xFFFFF) >> 17;
        bp->bigChacking = 1;
        bp->bigChackClock = ((bp->bigChackClock > 44 ? bp->bigChackClock : 90 - bp->bigChackClock) << 4);
        bp->bigChackID = (((bp->bigPoyoDeg + 0x80000) & 0xFFFFF) >> 18) & 1;
    }
    {
        BigBubbleMoveIndex *bm;

        if (bp->bigPoyoing) {
            bm = &bigBubbleMoveIndex[bp->bigPoyoID];

            if (bp->bigPoyoClock >= 30) {
                bp->bigPoyoing = 0;
            } else {
                bp->zr[0] = bm->hz[bp->bigPoyoClock];
                bp->zr[1] = bm->vz[bp->bigPoyoClock];
                xp += bm->hpo[bp->bigPoyoClock];
                yp += bm->vpo[bp->bigPoyoClock];
                bp->bigPoyoClock++;
            }
        } else {
            bm = bigBubbleMoveIndex;
            bp->zr[0] = bm->hz[29];
            bp->zr[1] = bm->vz[29];
        }
    }

    for (i = 0; i < 2; i++) {
        ttKSPRITE *spr = &bp->spr[i];
        ttTIM2_ENV *env = &bp->env[i];

        spr->xSize = bp->zr[0] << 4;
        spr->ySize = bp->zr[1] << 4;
        spr->prim = 0;
        spr->alpha = 128;

        spr->u0 = btbl[bp->type].dt[i].u1 << 4;
        spr->v0 = btbl[bp->type].dt[i].v1 << 4;
        spr->u1 = btbl[bp->type].dt[i].u2 << 4;
        spr->v1 = btbl[bp->type].dt[i].v2 << 4;

        ttMakeTIM2Env(ballRc[bigBubbleRomTbl[i]].w, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

        if ((bubbleQualTbl[bp->type].flag[0] & 0xF000) && bp->grayfg) {
            prims = setDefaultEnv(shadeOTP);
            prims += setPluralClut(shadeOTP, plural, env->info.tex01.CBP, env->info.tex01.CBP, 9);
            plural++;
            activePlural[frame & 1]++;
            prims += ttPutKSprite(shadeOTP, spr, xp - spr->xSize / 2, yp - spr->ySize / 2,
                    i * 2 + zp, env);
            ttAdd2OTZ(shadeOTZP, zp + i, prims);
        } else {
            prims = setDefaultEnv(shadeOTP);
            prims += setPluralClut(shadeOTP, plural, env->info.tex01.CBP, env->info.tex01.CBP,
                    bigBubbleClutOffsetDt[bp->type - BT_LBLACK]);
            plural++;
            activePlural[frame & 1]++;
            prims += ttPutKSprite(shadeOTP, spr, xp + field->sox - spr->xSize / 2,
                    yp - spr->ySize / 2, zp + i, env);
            ttAdd2OTZ(shadeOTZP, zp + i, prims);
        }
    }
    {
        int c;

        if (bp->bigChacking) {
            if (bp->bigChackClock + 8 >= 1440) {
                bp->bigChacking = 0;
            } else {
                bp->bigChackR += bp->bigChackID == 0 ? 2048 : -2048;
                if (bp->bigChackR > 0x20000) {
                    bp->bigChackR = 0x20000;
                }
                if (bp->bigChackR < -0x20000) {
                    bp->bigChackR = -0x20000;
                }
            }
            c = bp->bigChackClock >> 4;
        } else {
            if (bp->bigChackR > 0) {
                if ((bp->bigChackR -= 4096) < 0) {
                    bp->bigChackR = 0;
                }
            } else if (bp->bigChackR < 0) {
                if ((bp->bigChackR += 4096) > 0) {
                    bp->bigChackR = 0;
                }
            }
            c = bp->bigChackClock;
        }

        yp += (c <= 44 ? 22 - c : c - 67) << 3;
        chackID = bp->bigChacking == 0 ? c <= 44 ? c % 15 / 5 : 3 : c % 12 < 6 ? 4 : 5;

        if (bp->bigChacking == 0) {
            bp->bigChackClock = (bp->bigChackClock + 1) % 90;
        } else {
            bp->bigChackClock += 8;
        }
    }

    for (i = 0; i == 0; i++) {
        ttKRSPRITE *spr = &bp->rspr[i];
        ttTIM2_ENV *env = &bp->env[2];

        spr->xSize = 1280;
        spr->ySize = 1024;
        spr->prim = 0;
        spr->alpha = 128;

        if (bp->bigChackID == 0) {
            spr->u0 = bigChackUV[chackID].u0 << 4;
            spr->v0 = bigChackUV[chackID].v0 << 4;
            spr->u1 = bigChackUV[chackID].u1 << 4;
            spr->v1 = bigChackUV[chackID].v1 << 4;
        } else {
            spr->u0 = bigChackUV[chackID].u1 << 4;
            spr->v0 = bigChackUV[chackID].v0 << 4;
            spr->u1 = bigChackUV[chackID].u0 << 4;
            spr->v1 = bigChackUV[chackID].v1 << 4;
        }

        ttMakeTIM2Env(ballRc[bigBubbleRomTbl[i + 2]].w, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

        if ((bubbleQualTbl[bp->type].flag[0] & 0xF000) && bp->grayfg) {
            env->info.tex01e0.CBP = ballRc->param[1];
            prims = setDefaultEnv(shadeOTP);
            prims += ttPutKRSprite(shadeOTP, spr, xp, bigChackUV[chackID].yo + yp, zp + i, bp->bigChackR, 640, 512,
                    env);
            ttAdd2OTZ(shadeOTZP, zp + i, prims);
        } else {
            prims = setDefaultEnv(shadeOTP);
            prims += setPluralClut(shadeOTP, plural, env->info.tex01.CBP, env->info.tex01.CBP,
                    bigBubbleClutOffsetDt[bp->type - BT_LBLACK]);
            plural++;
            activePlural[frame & 1]++;
            prims += ttPutKRSprite(shadeOTP, spr, xp + field->sox, bigChackUV[chackID].yo + yp, zp + 1, bp->bigChackR,
                    640, 512, env);
            ttAdd2OTZ(shadeOTZP, zp + i, prims);
        }
    }
}

/*
================
dispSitenMouth
================
*/
void dispSitenMouth(BUBBLE *bp, struct FIELD *field, int xp, int yp, int zp)
{
    int prims;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;

    if (bp->zr[0] != 0x100000) {
        return;
    }
    spr = &bp->spr[1];
    env = &bp->env[1];

    spr->prim = 0;
    spr->alpha = 128;
    spr->xSize = 512;
    spr->ySize = 512;
    spr->u0 = spr->v0 = 0;
    spr->u1 = spr->xSize;
    spr->v1 = spr->ySize;

    ttMakeTIM2Env(ballRc[Rom_c_tim_sblockb1_tm2].w, env);
    env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    prims = setDefaultEnv(shadeOTP);
    prims += setPluralClut(shadeOTP, plural, env->info.tex01.CBP, env->info.tex01.CBP,
            ((bp->randomClock + frame) >> 1) % 14 + 1);
    plural++;
    activePlural[frame & 1]++;

    prims += setScissor(shadeOTP, field->scissor, 0, 20, 639, 223);

    prims += ttPutKSprite(shadeOTP, spr, xp - spr->xSize / 2, yp - spr->ySize / 2, zp, env);
    ttAdd2OTZ(shadeOTZP, zp, prims);
}

static unsigned char fnebTbl[][6] = {
    { 0, 1, 5, 2, 4, 3 },
    { 1, 0, 2, 5, 3, 4 },
    { 1, 2, 0, 3, 5, 4 },
    { 2, 1, 3, 0, 4, 5 },
    { 2, 3, 1, 4, 0, 5 },
    { 3, 2, 4, 1, 5 },
    { 3, 4, 2, 5, 1 },
    { 4, 3, 5, 2, 0, 1 },
    { 4, 5, 3, 0, 2, 1 },
    { 5, 4, 0, 3, 1, 2 },
    { 5, 0, 4, 1, 3, 2 },
    { 0, 5, 1, 4, 2, 3 }
};

/*
================
findNearEmptyBubble

The place in the field that (xp, yp) belongs to.
================
*/
BUBBLE *findNearEmptyBubble(FIELD *field, BUBBLEWORK *bw, int xp, int yp, int *x, int *y)
{
    int tx;
    int ty;

    xp >>= 4;
    yp >>= 4;

    ty = yp / 27 + 1;
    if (ty < 0) {
        ty = 0;
    }
    if (ty > bw->ynum - 1) {
        ty = bw->ynum - 1;
    }
    if ((ty + field->dlevel) & 1) {
        tx = xp / 32;
    } else {
        tx = (xp - 16) / 32;
        if (tx == bw->xnum - 1) {
            tx = bw->xnum - 2;
        }
    }
    *x = tx;
    *y = ty;
    return field->bw.bubble + tx + bw->xnum * ty;
}

/*
================
findNearEmptyBubble2
================
*/
BUBBLE *findNearEmptyBubble2(FIELD *field, BUBBLEWORK *bw, int xp, int yp, int fx, int fy, int *x, int *y)
{
    int tx;
    int ty;
    int dxp;
    int dyp;
    BUBBLE *bp;

    dxp = xp >> 4;
    dyp = yp >> 4;

    ty = dyp / 27 + 1;
    if (ty < 0) {
        ty = 0;
    }
    if (ty > bw->ynum - 1) {
        ty = bw->ynum - 1;
    }
    if ((ty + field->dlevel) & 1) {
        tx = dxp / 32;
    } else {
        tx = (dxp - 16) / 32;
        if (tx == bw->xnum - 1) {
            tx = bw->xnum - 2;
        }
    }
    bp = &bw->bubble[bw->xnum * ty + tx];

    if (bp->type != BT_NONE || (bp->type == BT_NONE && gameStatus.mode == HITORI_DE_PUZZLE && gameStatus.htype != -1
            && (field->HFwork[tx * 2 + 1 - ((ty + field->dlevel) & 1) + ty * field->xnum * 2]
            || field->HFwork[tx * 2 + 1 - ((ty + field->dlevel) & 1) + ty * field->xnum * 2 + 1]))) {
        int i;
        int m;
        int fxp;
        int fyp;
        unsigned char *ft;

        fxp = bw->bubble[bw->xnum * fy + fx].xp;
        fyp = bw->bubble[bw->xnum * fy + fx].yp;

        ft = fnebTbl[m = ((int) (atan2f(yp - fyp, xp - fxp) * 524288.0f / 3.1415927f) / 87381 + 12) % 12];

        for (i = 0; i < 6; i++) {
            int ntx;
            int nty;
            BUBBLE *bp;

            if (findNearEmptyBubbleSub(field, bw, fx, fy, &ntx, &nty, ft[i])) {
                bp = &bw->bubble[bw->xnum * nty + ntx];

                if (bp->type != BT_NONE) {
                    continue;
                }

                if (gameStatus.mode == HITORI_DE_PUZZLE && gameStatus.htype != -1
                        && (field->HFwork[ntx * 2 + 1 - ((nty + field->dlevel) & 1) + nty * field->xnum * 2]
                        || field->HFwork[ntx * 2 + 1 - ((nty + field->dlevel) & 1) + nty * field->xnum * 2 + 1])) {
                    continue;
                }

                tx = ntx;
                ty = nty;
                break;
            } else {
                printf("found work edge.\n");
            }
        }
    }

    *x = tx;
    *y = ty;
    return field->bw.bubble + tx + bw->xnum * ty;
}

/*
================
findNearEmptyBubbleSub

The place beside (x, y) in direction dir.
================
*/
int findNearEmptyBubbleSub(FIELD *field, BUBBLEWORK *bw, int x, int y, int *tx, int *ty, int dir)
{
    if ((y + field->dlevel) & 1) {
        switch (dir) {
        case 3:
            if (x) {
                *tx = x - 1;
                *ty = y;
                return 1;
            }
            // fall through
        case 0:
            if (x != bw->xnum - 1) {
                *tx = x + 1;
                *ty = y;
                return 1;
            }
            // fall through
        case 4:
            if (x && y) {
                *tx = x - 1;
                *ty = y - 1;
                return 1;
            }
            // fall through
        case 5:
            if (x != bw->xnum - 1 && y) {
                *tx = x;
                *ty = y - 1;
                return 1;
            }
            // fall through
        case 2:
            if (x && y != bw->ynum - 1) {
                *tx = x - 1;
                *ty = y + 1;
                return 1;
            }
            // fall through
        case 1:
            if (x != bw->xnum - 1 && y != bw->ynum - 1) {
                *tx = x;
                *ty = y + 1;
                return 1;
            }
        }
    } else {
        switch (dir) {
        case 3:
            if (x) {
                *tx = x - 1;
                *ty = y;
                return 1;
            }
            // fall through
        case 0:
            if (x != bw->xnum - 2) {
                *tx = x + 1;
                *ty = y;
                return 1;
            }
            // fall through
        case 4:
            if (y) {
                *tx = x;
                *ty = y - 1;
                return 1;
            }
            // fall through
        case 5:
            if (y) {
                *tx = x + 1;
                *ty = y - 1;
                return 1;
            }
            // fall through
        case 2:
            if (y != bw->ynum - 1) {
                *tx = x;
                *ty = y + 1;
                return 1;
            }
            // fall through
        case 1:
            if (y != bw->ynum - 1) {
                *tx = x + 1;
                *ty = y + 1;
                return 1;
            }
        }
    }
    return 0;
}

/*
================
loadBubbleRom
================
*/
void loadBubbleRom(RomCtrl **rc, int ballSet)
{
    int i;
    int bt_q;
    int *brtbl;
    int *brtbl0;
    int bp = basePointer;

    brtbl0 = bubbleRomTbl[ballSet];

    bt_q = 0;
    brtbl = brtbl0;
    while (*brtbl >= 0) {
        brtbl++;
        bt_q++;
    }
    initRomCtrl0(rc, bt_q);

    initRacFile(RF_ballrom);
    for (i = 0, brtbl = brtbl0; i < bt_q; i++, brtbl++) {
        loadRomFile0(RF_ballrom, *brtbl, &basePointer, &(*rc)[i]);
    }
    closeRacFile(RF_ballrom);
}

/*
================
freeBubbleRom
================
*/
void freeBubbleRom(RomCtrl **rc, int ballSet)
{
    int i;    // unused in the original as well
    int bt_q;
    int *brtbl;
    int *brtbl0 = bubbleRomTbl[ballSet];

    bt_q = 0;
    brtbl = brtbl0;
    while (*brtbl >= 0) {
        brtbl++;
        bt_q++;
    }
    freeRomCtrl0(RF_ballrom, rc, bt_q);
}

/*
================
brand

One of the colours whose bits are set in d, at random.
================
*/
int brand(int d)
{
    return brand2(d, 1);
}

/*
================
brand2

The same, or df when there is none.
================
*/
int brand2(int d, int df)
{
    int i;
    int k;
    int kr;
    int kb[32];

    if (df == 32) {
        df = 1;
    }
    for (i = 31, k = 0; i >= 0; i--) {
        if ((d >> i) & 1) {
            kb[k++] = i;
        }
    }
    if (k) {
        kr = krand();
        return kb[((kr & 0x7FFF) * k) >> 15];
    } else {
        return df;
    }
}

/*
================
bcount

The number of bits.
================
*/
int bcount(int d)
{
    int i;
    int result;

    for (i = 31, result = 0; i >= 0; i--, d *= 2) {
        if (d < 0) {
            result++;
        }
    }
    return result;
}

static const unsigned char fbwCpuDt[10] = { 94, 222, 254, 254, 222, 254, 255, 254, 254, 222 };

/*
================
fallBubbleWork

Moves all lines one down and fills the first with s, or at random.
================
*/
int fallBubbleWork(BUBBLEWORK *bw, unsigned char *s)
{
    int x;
    int y;
    int result;
    BUBBLE *bp;

    if (gameStatus.mode) {
        for (x = 0, bp = bw->bubble; x < bw->xnum; x++, bp++) {
            int bt;
            int xpos;
            int ypos;

            xpos = x * 512 + 256;
            if (bw->field->dlevel & 1) {
                xpos += 256;
            }
            ypos = -176;

            if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) != 0x40) {
                if (s) {
                    bt = s[x];
                } else if (gameStatus.mode == CPU_TAISEN) {
                    bt = brand(fbwCpuDt[gameStatus.round]);
                } else if (gameStatus.umode == UM_NORMAL) {
                    bt = brand(222);
                } else if (gameStatus.isChain == 0) {
                    bt = brand(254);
                } else {
                    bt = brand(94);
                }
                if ((bw->field->dlevel & 1) && x == bw->xnum - 1) {
                    bt = BT_CLOSE;
                }
            } else {
                bt = bp->type;
            }

            initBubble(bp, bw->field, xpos, ypos, bt);

            bp->rfg = 0;
        }
    }

    for (y = bw->ynum - 2; y >= 0; y--) {
        for (x = 0; x < bw->xnum; x++) {
            bw->bubble[bw->xnum * (y + 1) + x] = bw->bubble[bw->xnum * y + x];
            bw->bubble[bw->xnum * (y + 1) + x].yp += 432;
        }
    }

    for (x = 0, bp = bw->bubble; x < bw->xnum; x++, bp++) {
        int bt;
        int xpos;
        int ypos;

        if (gameStatus.mode == HITORI_DE_PUZZLE) {
            bt = BT_NONE;
        } else {
            bt = BT_SITEN;
        }
        xpos = x * 512 + 256;
        if (!(bw->field->dlevel & 1)) {
            xpos += 256;
        }
        ypos = -176;

        if (!(bw->field->dlevel & 1) && x == bw->xnum - 1) {
            bt = BT_CLOSE;
        }
        initBubble(bp, bw->field, xpos, ypos, bt);

        bp->rfg = 0;
    }

    tearReflectBlockAtBottom(bw);
    checkBottom(bw);
    checkBubbleSolid(bw->field, bw);
    result = checkBottom(bw);
    releaseWaitingBubbles(&bw->field->mbw);

    return result;
}

/*
================
checkBottom

Whether a bubble has reached the last line.
================
*/
int checkBottom(BUBBLEWORK *bw)
{
    int x;
    int y;    // unused in the original as well
    int result;
    BUBBLE *bp;
    int fallen;

    result = 0;

    fallen = 0;

    for (x = 0; x < bw->xnum; x++, bp++) {
        bp = &bw->bubble[bw->xnum * (bw->ynum - 1) + x];

        switch (bubbleQualTbl[bp->type].flag[0] & 0xF00) {
        case 0x100:
            result = 1;
            break;
        case 0x200:
            fallen += fallBubble(bw->field, bp, 0);
            break;
        }
    }

    if (fallen) {
        SE_ON(SE_FALL_2);
    }
    return result;
}

/*
================
tearReflectBlockAtBottom
================
*/
void tearReflectBlockAtBottom(BUBBLEWORK *bw)
{
    int x;
    BUBBLE *bp = &bw->bubble[bw->xnum * 11];

    for (x = 0; x < bw->xnum; x++, bp++) {
        if (bp->type != BT_REFLECT && bp->type != BT_DPR && bp->type != BT_DPL) {
            continue;
        }
        newTearMBubble(bw->field, bp);
        bp->type = BT_NONE;
        SE_ON(SE_DUMPER_BROKE);
    }
}

/*
================
grayBubbleWork

Turns the lines from sy to ey grey, counted from the bottom.
================
*/
int grayBubbleWork(BUBBLEWORK *bw, int sy, int ey)
{
    int x;
    int y;

    if (sy >= bw->ynum - 1 || ey >= bw->ynum) {
        return 1;
    }
    for (y = bw->ynum - 1 - sy; y >= bw->ynum - 1 - ey; y--) {
        for (x = 0; x < bw->xnum; x++) {
            bw->bubble[bw->xnum * y + x].grayfg = 1;
        }
    }
    return 0;
}

/*
================
checkBottomBubbleLine

The lowest line with a bubble, or -1.
================
*/
int checkBottomBubbleLine(BUBBLEWORK *bw)
{
    int x;
    int y;
    BUBBLE *bp;

    for (y = bw->ynum - 1; y >= 0; y--) {
        bp = &bw->bubble[bw->xnum * y];

        for (x = 0; x < bw->xnum; x++, bp++) {
            if (!(bubbleQualTbl[bp->type].flag[0] & 0xF0000)) {
                return y;
            }
        }
    }
    return -1;
}

/*
================
checkClearBubble

Whether the field is empty.
================
*/
int checkClearBubble(BUBBLEWORK *bw)
{
    int i;
    BUBBLE *bp;

    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        if (!(bubbleQualTbl[bp->type].flag[0] & 0xF0000)) {
            return 0;
        }
    }
    return 1;
}

/*
================
calcFallScore

2 to the power of num.
================
*/
int calcFallScore(int num)
{
    int i;
    unsigned int result = 2;

    for (i = 1; i < num; i++) {
        result *= 2;
    }
    return result;
}

/*
================
fallBubble

The bubble leaves its place and falls after timing frames. Returns 1, or 0 for what can't fall.
================
*/
int fallBubble(FIELD *field, BUBBLE *bp, int timing)
{
    int result = 0;

    if ((bubbleQualTbl[bp->type].flag[0] & 0xF0) != 0x40) {
        if (bp->type == BT_SITEN) {
            newREraseMBubble(field, bp);
        } else {
            newFallMBubble(field, bp, timing);
            result = 1;
        }
    }

    bp->type = BT_NONE;
    field->nowFallingBubbles++;

    return result;
}

/*
================
registReflectHit
================
*/
void registReflectHit(BUBBLEWORK *bw)
{
    int x;
    int y;
    int i;
    BUBBLE *bp;

    for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
        for (x = 0; x < bw->xnum; x++, bp++) {
            if (bp->type != BT_REFLECT) {
                continue;
            }
            for (i = 0; i < 4; i++) {
                if (bp->reflectBlockType[i]) {
                    int xo = (i & 1) * 256 - 256;
                    int yo = i / 2 * 216 - 216;

                    registSolid0(&bw->field->sw, SWT_U, bp->yp + yo, bp->xp + xo, bp->xp + xo + 255, bw->field->id,
                            bw->xnum * y + x, i);
                    registSolid0(&bw->field->sw, SWT_D, bp->yp + yo + 215, bp->xp + xo, bp->xp + xo + 255,
                            bw->field->id, bw->xnum * y + x, i);
                    registSolid0(&bw->field->sw, SWT_L, bp->xp + xo, bp->yp + yo, bp->yp + yo + 215, bw->field->id,
                            bw->xnum * y + x, i);
                    registSolid0(&bw->field->sw, SWT_R, bp->xp + xo + 255, bp->yp + yo, bp->yp + yo + 215,
                            bw->field->id, bw->xnum * y + x, i);
                }
            }
        }
    }
}

/*
================
registDumperHit
================
*/
void registDumperHit(BUBBLEWORK *bw)
{
    int x;
    int y;
    int i;    // unused in the original as well
    BUBBLE *bp;

    for (y = 0, bp = bw->bubble; y < bw->ynum; y++) {
        for (x = 0; x < bw->xnum; x++, bp++) {
            if (bp->type != BT_DPR && bp->type != BT_DPL) {
                continue;
            }
            registSolid0(&bw->field->sw, SWT_U, bp->yp - 224, bp->xp - 224, bp->xp + 224, bw->field->id,
                    bw->xnum * y + x, 0);
            registSolid0(&bw->field->sw, SWT_D, bp->yp + 224, bp->xp - 224, bp->xp + 224, bw->field->id,
                    bw->xnum * y + x, 0);
            registSolid0(&bw->field->sw, SWT_L, bp->xp - 224, bp->yp - 224, bp->yp + 224, bw->field->id,
                    bw->xnum * y + x, 0);
            registSolid0(&bw->field->sw, SWT_R, bp->xp + 224, bp->yp - 224, bp->yp + 224, bw->field->id,
                    bw->xnum * y + x, 0);
        }
    }
}

/*
================
putbw

Prints the marks of the search in the field, for a test.
================
*/
void putbw(BUBBLEWORK *bw)
{
    int i;
    BUBBLE *bp;
    int base_x = bw->field->baseXp;
    int base_y = bw->field->baseYp;

    if (ccc == 0) {
        return;
    }
    useFont(&normal_font);
    color(pFont->cols[COL_WHITE]);
    for (i = 0, bp = bw->bubble; i < bw->num; i++, bp++) {
        if (!(bp->chfg & 0x80)) {
            locate(bp->xp + base_x - 128, bp->yp + base_y - 128);
            sprintf(c, "%d", bp->chfg & 0xF);
            pstr(c);
        } else {
            locate(bp->xp + base_x - 256, bp->yp + base_y - 128);
            sprintf(c, "%02X", bp->chfg);
            pstr(c);
        }
    }

    ttDelayTask(1);
}

/*
================
releaseWaitingBubbles

Bubbles that wait to fall may go.
================
*/
void releaseWaitingBubbles(MBUBBLEWORK *mbw)
{
    int i;
    MBUBBLE *mb;

    for (i = 0, mb = mbw->mbubble; i < 128; i++, mb++) {
        if (mb->stat == MBS_FALL && mb->fallWaitFg == 1) {
            mb->fallWaitFg = 0;
        }
    }
}

/*
================
getBubbleStatus

The types of the bubbles around (x, y), with -1 at the end.
================
*/
char *getBubbleStatus(FIELD *field, BUBBLEWORK *bw, int x, int y)
{
    unsigned char *r = getBubbleStatusResult;
    BUBBLE *bp = &bw->bubble[bw->xnum * y + x];

    if ((y + field->dlevel) & 1) {
        if (x) {
            *r++ = bp[-1].type;
        }
        if (x != bw->xnum - 1) {
            *r++ = bp[1].type;
        }
        if (x && y) {
            *r++ = bp[-1 - bw->xnum].type;
        }
        if (x != bw->xnum - 1 && y) {
            *r++ = bp[-bw->xnum].type;
        }
        if (x && y != bw->ynum - 1) {
            *r++ = bp[bw->xnum - 1].type;
        }
        if (x != bw->xnum - 1 && y != bw->ynum - 1) {
            *r++ = bp[bw->xnum].type;
        }
    } else {
        if (x) {
            *r++ = bp[-1].type;
        }
        if (x != bw->xnum - 2) {
            *r++ = bp[1].type;
        }
        if (y) {
            *r++ = bp[-bw->xnum].type;
        }
        if (y) {
            *r++ = bp[1 - bw->xnum].type;
        }
        if (y != bw->ynum - 1) {
            *r++ = bp[bw->xnum].type;
        }
        if (y != bw->ynum - 1) {
            *r++ = bp[bw->xnum + 1].type;
        }
    }
    *r = 255;

    return getBubbleStatusResult;
}

/*
================
dispAttackEffect
================
*/
void dispAttackEffect(BUBBLE *bp, FIELD *field, int xp, int yp, int zp)
{
    int prims;
    ttKSPRITE *spr = &bp->spr[1];
    ttTIM2_ENV *env = &bp->env[1];

    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = 0;
    spr->v0 = 0;
    spr->u1 = 768;
    spr->v1 = 768;
    spr->xSize = spr->u1 - spr->u0;
    spr->ySize = spr->v1 - spr->v0;

    ttMakeTIM2Env(ballRc[Rom_c_tim_bkogekj0_tm2].w, env);
    env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    prims = setDefaultEnv(shadeOTP);
    prims += ttPutKSprite(shadeOTP, spr, field->baseXp + xp - spr->xSize / 2,
            field->baseYp + yp + 96 - spr->ySize / 2, zp, env);
    ttAdd2OTZ(shadeOTZP, zp, prims);
}

/*
================
cpb

mode isn't used.
================
*/
static void cpb(BUBBLE *tbp, BUBBLE *fbp, int mode)
{
    *(BUBBLE_BASE *) tbp = *(BUBBLE_BASE *) fbp;
}
