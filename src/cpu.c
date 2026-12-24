// cpu.c -- the computer player

#include "common.h"

static void move_shooter(CPU_WORK *cpu);

static u_char t00_mog[] = { 1, 0, 0, 2, 30 };
static u_char t00_pinky[] = { 1, 1, 0, 1, 60 };
static u_char t00_mrAt[] = { 1, 0, 1, 0, 60 };
static u_char t00_wolo[] = { 2, 1, 1, 1, 10 };
static u_char t00_catch[] = { 2, 1, 1, 1, 30 };
static u_char t00_missT[] = { 2, 1, 1, 0, 30 };
static u_char t00_tomyam[] = { 2, 1, 0, 0, 60 };
static u_char t00_pukadon[] = { 2, 0, 1, 0, 30 };
static u_char t00_fungila[] = { 3, 0, 1, 0, 10 };
static u_char t00_katze[] = { 3, 0, 1, 0, 10 };
static u_char t01_mog[] = { 1, 0, 0, 2, 30 };
static u_char t01_pinky[] = { 1, 1, 0, 1, 60 };
static u_char t01_mrAt[] = { 1, 1, 0, 0, 60 };
static u_char t01_wolo[] = { 2, 1, 0, 1, 10 };
static u_char t01_catch[] = { 2, 1, 0, 1, 30 };
static u_char t01_missT[] = { 2, 1, 0, 0, 30 };
static u_char t01_tomyam[] = { 2, 1, 0, 0, 60 };
static u_char t01_pukadon[] = { 2, 1, 1, 0, 30 };
static u_char t01_fungila[] = { 3, 1, 0, 0, 10 };
static u_char t01_katze[] = { 3, 1, 0, 0, 10 };
static u_char *cpu_data_tbl[][2] = {
    { t00_katze, t01_katze },
    { t00_mrAt, t01_mrAt },
    { t00_catch, t01_catch },
    { t00_mog, t01_mog },
    { t00_pukadon, t01_pukadon },
    { t00_missT, t01_missT },
    { t00_pinky, t01_pinky },
    { t00_wolo, t01_wolo },
    { t00_tomyam, t01_tomyam },
    { t00_fungila, t01_fungila }
};
static CPU_WORK cpuwork[2];
static char *bubSt;

/*
================
initCPU
================
*/
CPU_WORK *initCPU(PL *player)
{
    CPU_WORK *cpu;

    cpu = &cpuwork[player->side];
    cpu->player = player;
    cpu->mode = 0;
    return cpu;
}

/*
================
mode_init

A player who is close to losing gets the second row of the table.
================
*/
static void mode_init(CPU_WORK *cpu)
{
    int temp;

    temp = 0;
    if (checkBottomBubbleLine(&cpu->player->field->bw) > 8) {
        temp++;
    }
    cpu->tbl = cpu_data_tbl[cpu->player->type][temp];

    cpu->shotdeg = -0x3C000;
    cpu->shot_wait = 0;
    cpu->kyori = 0;
    cpu->mx = 0;
    cpu->my = 0;
    cpu->xabs = 0;
    cpu->tamatype = 0;
    cpu->tx = 0;
    cpu->ty = 0;
    cpu->hitCnt = 0;

    cpu->giveup_shotdeg = 0;
    cpu->giveup_kyori = 0;
    cpu->giveup_mx = 0;
    cpu->giveup_my = 0;
    cpu->giveup_xabs = 0;
    cpu->giveup_tx = 0;
    cpu->giveup_ty = 0;

    cpu->same_shotdeg = 0;
    cpu->same_mx = 0;
    cpu->same_my = 0;
    cpu->same_kyori = 0;
    cpu->same_xabs = 0;
    cpu->same_cnt = 0;
    cpu->same_tx = 0;
    cpu->same_ty = 0;
}

/*
================
giveup_set
================
*/
static void giveup_set(CPU_WORK *cpu)
{
    cpu->giveup_shotdeg = cpu->shotdeg;
    cpu->giveup_mx = cpu->mx;
    cpu->giveup_my = cpu->my;
    cpu->giveup_kyori = cpu->kyori;
    cpu->giveup_xabs = cpu->xabs;
    cpu->giveup_tx = cpu->tx;
    cpu->giveup_ty = cpu->ty;
}

/*
================
giveup_check

Keeps the shot that is best when nothing fits: the farthest to the right or the highest, as the table says.
================
*/
static void giveup_check(CPU_WORK *cpu)
{
    switch (cpu->tbl[1]) {
    case 0:
        if (cpu->giveup_mx < cpu->mx) {
            giveup_set(cpu);
        } else if (cpu->giveup_mx == cpu->mx) {
            if (abs(cpu->giveup_shotdeg) > abs(cpu->shotdeg)) {
                giveup_set(cpu);
            }
        }
        break;
    case 1:
        if (cpu->giveup_my > cpu->my) {
            giveup_set(cpu);
        } else if (cpu->giveup_my == cpu->my) {
            if (abs(cpu->giveup_shotdeg) > abs(cpu->shotdeg)) {
                giveup_set(cpu);
            }
        }
        break;
    }
}

/*
================
giveup_init
================
*/
static int giveup_init(CPU_WORK *cpu)
{
    switch (cpu->tbl[1]) {
    case 0:
        cpu->giveup_mx = 1;
        return;
    case 1:
        cpu->giveup_my = 12;
        return;
    }
}

/*
================
same_set
================
*/
static void same_set(CPU_WORK *cpu)
{
    cpu->same_shotdeg = cpu->shotdeg;
    cpu->same_mx = cpu->mx;
    cpu->same_my = cpu->my;
    cpu->same_kyori = cpu->kyori;
    cpu->same_xabs = cpu->xabs;
    cpu->same_tx = cpu->tx;
    cpu->same_ty = cpu->ty;
    cpu->same_cnt = cpu->cnt;
}

/*
================
same_check

Keeps the shot that touches the most bubbles of its colour.
================
*/
static int same_check(CPU_WORK *cpu)
{
    if (cpu->my >= 12) {
        return;
    }
    switch (cpu->tbl[2]) {
    case 0:
        if (cpu->same_my < cpu->my) {
            if (cpu->same_cnt <= cpu->cnt) {
                same_set(cpu);
            }
        } else if (cpu->same_my == cpu->my) {
            if (abs(cpu->same_shotdeg) > abs(cpu->shotdeg)) {
                if (cpu->same_cnt <= cpu->cnt) {
                    same_set(cpu);
                }
            }
        }
        return;
    case 1:
        if (cpu->same_my > cpu->my) {
            if (cpu->same_cnt <= cpu->cnt) {
                same_set(cpu);
            }
        } else if (cpu->same_my == cpu->my) {
            if (abs(cpu->same_shotdeg) > abs(cpu->shotdeg)) {
                if (cpu->same_cnt <= cpu->cnt) {
                    same_set(cpu);
                }
            }
        }
        return;
    }
}

/*
================
same_init
================
*/
static int same_init(CPU_WORK *cpu)
{
    switch (cpu->tbl[2]) {
    case 0:
        cpu->same_my = 0;
        return;
    case 1:
        cpu->same_my = 12;
        return;
    }
}

/*
================
angle_offset

Makes a good shot miss a little, now and then.
================
*/
static void angle_offset(CPU_WORK *cpu)
{
    switch (cpu->tbl[3]) {
    case 1:
        if (!krand()) {
            cpu->shotdeg += 8192;
            if (cpu->shotdeg > 0x3C000) {
                cpu->shotdeg = 0x3C000;
            }
        } else if (!krand()) {
            cpu->shotdeg -= 8192;
            if (cpu->shotdeg < -0x3C000) {
                cpu->shotdeg = -0x3C000;
            }
        }
        break;
    case 2:
        if (!krand()) {
            cpu->shotdeg += ((krand() % 3) + 1) * 8192;
            if (cpu->shotdeg > 0x3C000) {
                cpu->shotdeg = 0x3C000;
            }
        } else if (!krand()) {
            cpu->shotdeg -= ((krand() % 3) + 1) * 8192;
            if (cpu->shotdeg < -0x3C000) {
                cpu->shotdeg = -0x3C000;
            }
        }
        break;
    }
}

/*
================
star_check
================
*/
int star_check(CPU_WORK *cpu)
{
    same_check(cpu);
}

/*
================
mode_search_hit

Tries the next angles, as many for each frame as the table says. Returns 1 after the last one.
================
*/
static int mode_search_hit(CPU_WORK *cpu)
{
    int i;
    int cx;    // unused in the original as well
    int sameNmb;    // unused in the original as well
    int ret;
    MBUBBLE _mb;
    MBUBBLE *mb;
    HITINFO *hi;
    BUBBLE *bp;    // unused in the original as well

    ret = 0;
    mb = &_mb;

    cpu->loop_count = *cpu->tbl;
    while (--cpu->loop_count >= 0) {
        newShotMBubble0(cpu->player->field, mb, cpu->player->nowBubble.type, cpu->player->bxp, cpu->player->byp,
                cpu->shotdeg - 0x40000);

        mb->xp += (int) (mb->speed * 60.0f * cos(ANG2RAD(mb->deg)));
        mb->yp += (int) (mb->speed * 60.0f * sin(ANG2RAD(mb->deg)));
        hi = checkBubbleWork0(cpu->player->field, mb, &cpu->player->field->bw, 1);

        if (hi && hi->type == HT_STICK_BUBBLE) {
            bubSt = getBubbleStatus(cpu->player->field, &cpu->player->field->bw, hi->tox, hi->toy);

            cpu->mx = hi->tox;
            cpu->my = hi->toy;

            cpu->xabs = abs(hi->hx - cpu->player->bxp);

            cpu->tx = hi->xcnt;
            cpu->ty = hi->ycnt;

            for (i = 0, cpu->cnt = 0; bubSt[i] != -1; i++) {
                if (bubSt[i] == cpu->player->nowBubble.type) {
                    cpu->cnt++;
                }
            }
            for (i = 0; bubSt[i] != -1; i++) {
                if (bubSt[i] == BT_STAR) {
                    star_check(cpu);
                }

                if (bubSt[i] == cpu->player->nowBubble.type) {
                    same_check(cpu);
                }

                if (bubSt[i] - BT_EBLACK == cpu->player->nowBubble.type) {
                    same_check(cpu);
                }
            }
        }
        if (hi && hi->tox) {
            giveup_check(cpu);
        }

        cpu->shotdeg += 8192;

        if (cpu->shotdeg > 0x3C000) {
            cpu->shotdeg = 0x3C000;
            ret = 1;
            break;
        }
    }

    return ret;
}

/*
================
cpu_main

Looks for a shot, turns to it, waits and shoots.
================
*/
void cpu_main(CPU_WORK *cpu)
{
    cpu->rawData = 0;

    switch (cpu->mode) {
    case 0:
        mode_init(cpu);
        if (cpu->player->field->nextBubbleStat == NBC_AVAIL) {
            cpu->mode++;
        }
        giveup_init(cpu);
        same_init(cpu);
        break;
    case 1:
        if (mode_search_hit(cpu)) {
            cpu->mode++;
        }
        break;
    case 2:
        if (cpu->same_cnt) {
            cpu->shotdeg = cpu->same_shotdeg;
        } else {
            cpu->shotdeg = cpu->giveup_shotdeg;
        }

        angle_offset(cpu);
        cpu->pldeg0 = cpu->player->deg;
        cpu->mode++;
        break;
    case 3:
        if (cpu->player->deg == cpu->shotdeg
                || ((cpu->player->deg - cpu->shotdeg) ^ (cpu->pldeg0 - cpu->shotdeg)) < 0) {
            cpu->shot_wait = cpu->tbl[4];
            cpu->mode++;
        }
        break;
    case 4:
        cpu->shot_wait -= 1;

        if (cpu->shot_wait < 0) {
            cpu->rawData |= PADshot;
            if (cpu->player->field->nextBubbleStat == NBC_WAIT) {
                cpu->mode++;
            }
        }
        break;
    case 5:
        if (cpu->player->field->nextBubbleStat == NBC_AVAIL) {
            cpu->mode = 0;
        }
        break;
    }
    if (cpu->player->field->nextBubbleStat == NBC_AVAIL) {
        move_shooter(cpu);
    } else {
        cpu->rawData = 0;
        setSlavePad(cpu->player->side, cpu->rawData);
    }
}

/*
================
move_shooter
================
*/
static void move_shooter(CPU_WORK *cpu)
{
    int data;

    data = cpu->shotdeg - cpu->player->deg;

    if (cpu->mode < 4) {
        if (data > 0) {
            cpu->rawData |= PADrotateR;
        } else if (data < 0) {
            cpu->rawData |= PADrotateL;
        }
    }
    setSlavePad(cpu->player->side, cpu->rawData);
}
