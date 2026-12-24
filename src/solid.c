// solid.c -- the list of solid edges that the bubbles are tested against

#include "common.h"

static char c[256];

/*
================
initSolidWork

Empties the list. goField fills it anew in every frame.
================
*/
void initSolidWork(SOLIDWORK *sw)
{
    sw->count = 0;
}

/*
================
registSolid
================
*/
void registSolid(SOLIDWORK *sw, int type, int lim, int min, int max)
{
    registSolid0(sw, type, lim, min, max, -1, 0, 0);
}

/*
================
registSolid0

Adds an edge to the list; without a word when it is full. fid, bid and rid say what the edge belongs to.
================
*/
void registSolid0(SOLIDWORK *sw, int type, int lim, int min, int max, int fid, int bid, int rid)
{
    SOLID *sp = &sw->solid[sw->count];

    if (sw->count >= 512) {
        return;
    }
    sp->type = type;
    sp->lim = lim;
    sp->min = min;
    sp->max = max;
    sp->fid = fid;
    sp->bid = bid;
    sp->rid = rid;

    sw->count++;
}
