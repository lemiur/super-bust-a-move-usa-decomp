// libot.c -- the drawing lists: DMA tags in order (OT), and a list of depths beside them (OTZ)

#include "common.h"

/*
================
ttGetCurrentTopOT
================
*/
static unsigned int *ttGetCurrentTopOT(ttOT *otP)
{
    return (unsigned int *) otP->otTopP;
}

/*
================
ttSwapOT

Goes to the other of the two buffers and empties it.
================
*/
void ttSwapOT(ttOT *otP)
{
    unsigned int *tempP;

    otP->otID ^= 1;

    otP->otP = otP->otTopP = &otP->ot[otP->otSize * otP->otID];

    tempP = (unsigned int *) otP->otTopP;
    *tempP++ = 0x70000000;
    *tempP++ = 0;
    *tempP++ = 0;
    *tempP++ = 0;
}

/*
================
ttSwapOTZ
================
*/
void ttSwapOTZ(ttOTZ *otzP)
{
    otzP->otzID ^= 1;
    otzP->otzP = otzP->otzTopP = &otzP->otz[otzP->otzSize * otzP->otzID];
}

/*
================
ttSortOTbyOTZ

Copies the tags to the third buffer, those with the lowest depth first; tags of the same depth keep their order.
================
*/
void ttSortOTbyOTZ(ttOT *otP, ttOTZ *otzP)
{
    int i;
    int n = 0;
    int count = otzP->otzP - otzP->otzTopP;
    u_long128 *sotP = &otP->ot[otP->otSize * 2];
    unsigned int *lsotP;

    while (1) {
        unsigned int lowZ = 0xFFFFFFFE;

        for (i = 0; i < count; i++) {
            if (otzP->otzTopP[i] < lowZ) {
                lowZ = otzP->otzTopP[i];
            }
        }
        if (lowZ == 0xFFFFFFFE) {
            break;
        }
        for (i = 0; i < count; i++) {
            if (otzP->otzTopP[i] == lowZ) {
                *sotP++ = otP->otTopP[i];
                otzP->otzTopP[i] = 0xFFFFFFFF;
                n++;
            }
        }
    }
    lsotP = (unsigned int *) sotP;

    *lsotP++ = 0x70000000;
    *lsotP++ = 0;
    *lsotP++ = 0;
    *lsotP++ = 0;
}

/*
================
ttInitOT
================
*/
void ttInitOT(ttOT *otP, u_long128 *buffP, unsigned int size)
{
    unsigned int *tempP;

    otP->otID = 0;
    otP->otP = otP->otTopP = otP->ot = buffP;
    otP->otSize = size;

    tempP = (unsigned int *) otP->otTopP;
    *tempP++ = 0x70000000;
    *tempP++ = 0;
    *tempP++ = 0;
    *tempP++ = 0;
}

/*
================
ttInitOTZ
================
*/
void ttInitOTZ(ttOTZ *otzP, unsigned int *buffP, unsigned int size)
{
    otzP->otzID = 0;
    otzP->otzP = otzP->otzTopP = otzP->otz = buffP;
    otzP->otzSize = size;
}

/*
================
ttSendOT_VIF1

Sends a list to the drawing hardware.
================
*/
void ttSendOT_VIF1(ttOT *otP, int isSync)
{
    unsigned int *topP;

    topP = ttGetCurrentTopOT(otP);

    *D1_QWC = 0;
    *D1_TADR = (unsigned int) topP & 0xFFFFFFF;
    *D_STAT = 2;
    FlushCache(0);

    *D1_CHCR = 0x45;

    printDmaTag((sceDmaChan *) D1_CHCR, topP, "host0:dmatag0");

    *D1_CHCR = 0x145;

    if (isSync) {
        sceGsSyncPath(0, 0);
    }
}

/*
================
ttAdd2OT

Adds the size quadwords at sourceP. They have to begin with their own VIF code.
================
*/
void ttAdd2OT(ttOT *otP, unsigned int *sourceP, unsigned int size)
{
    int _ra;
    int *ra = &_ra;
    unsigned int *tempP;

    SAVE_RA(ra);

    tempP = (unsigned int *) otP->otP++;
    *tempP++ = size | 0x30000000;
    *tempP++ = (unsigned int) sourceP;
    *tempP++ = 0;
    *tempP++ = 0;

    *tempP++ = 0x70000000;
    *tempP++ = 0;
    *tempP++ = 0;
    *tempP++ = 0;
}

/*
================
ttAdd2OTZ

Gives the last cnt entries of the drawing list the depth z.
================
*/
void ttAdd2OTZ(ttOTZ *otzP, unsigned int z, int cnt)
{
    while (cnt-- > 0) {
        *otzP->otzP++ = z;
    }
}

/*
================
ttAdd2OT_Direct

Adds data for the drawing hardware itself; the tag has the VIF code DIRECT.
================
*/
void ttAdd2OT_Direct(ttOT *otP, unsigned int *sourceP, unsigned int size)
{
    unsigned int *tempP;

    tempP = (unsigned int *) otP->otP++;
    *tempP++ = size | 0x30000000;
    *tempP++ = (unsigned int) sourceP;
    *tempP++ = 0;
    *tempP++ = size | 0x50000000;

    *tempP++ = 0x70000000;
    *tempP++ = 0;
    *tempP++ = 0;
    *tempP++ = 0;
}

/*
================
ttAdd2OT_DirectHL

The same with DIRECTHL, which waits for a texture that is on its way.
================
*/
void ttAdd2OT_DirectHL(ttOT *otP, unsigned int *sourceP, unsigned int size)
{
    unsigned int *tempP;

    tempP = (unsigned int *) otP->otP++;
    *tempP++ = size | 0x30000000;
    *tempP++ = (unsigned int) sourceP;
    *tempP++ = 0;
    *tempP++ = size | 0x51000000;

    *tempP++ = 0x70000000;
    *tempP++ = 0;
    *tempP++ = 0;
    *tempP++ = 0;
}
