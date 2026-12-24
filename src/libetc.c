// libetc.c -- sends textures and puts them into models

#include "common.h"

static const unsigned int texFlush[] = { 0x00008001, 0x10000000, 0x0000000E, 0, 0, 0, 0x0000003F, 0x0000003F };

/*
================
ttTIM2Add2OT

Adds the pictures of a TIM2 file, as ttSetTIM2TransInfo prepared them, to a drawing list.
================
*/
void ttTIM2Add2OT(ttOT *otP, ttTIM2_TRANS_INFO *infoP, int isFlush)
{
    int i;
    ttIMAGE_INFO *imageP;
    sceGsLoadImage *loadImageP;

    imageP = infoP->imageTopP;
    loadImageP = infoP->loadImageP;

    for (i = 0; i < infoP->imageNum; i++, imageP++, loadImageP++) {
        ttAdd2OT_DirectHL(otP, (unsigned int *) loadImageP, 6);

        ttAdd2OT_DirectHL(otP, (unsigned int *) imageP->imageP, imageP->imageSize);
    }
    if (isFlush) {
        ttAdd2OT_DirectHL(otP, texFlush, 2);
    }
}

/*
================
ttDBTexBind

Writes the texture registers of texInfoP into the model at the places that its elements have for them.
================
*/
void ttDBTexBind(u_long128 *dbP, ttTIM2_INFO *texInfoP)
{
    unsigned int *tempP;
    unsigned int *nextP;
    unsigned int *regP;
    unsigned int version;
    unsigned int length;
    unsigned int elementLength;
    unsigned int elementInfo;
    unsigned int texID;
    unsigned int d3;
    unsigned int regsNum;

    tempP = (unsigned int *) dbP;

    length = *tempP;
    version = tempP[1];
    tempP += 4;

    printf("%d\n", version);

    tempP += 4;

    while (1) {
        elementLength = *tempP++;
        elementInfo = *tempP++;
        texID = *tempP++;
        texID &= 0xFF;
        printf("texID:%d\n", texID);
        d3 = *tempP++;
        if (elementLength == 0xFFFFFFFF) {
            break;
        }
        regsNum = elementInfo & 0xF;
        nextP = &tempP[elementLength * 4];

        printf("%d\n", regsNum);
        regP = tempP;

        if (regsNum) {
            {
                sceGifTag *gifP;

                gifP = (sceGifTag *) tempP;
                gifP->EOP = 1;
                tempP += 4;

                if ((int) gifP->FLG == 1) {
                    long *dP;

                    dP = (long *) tempP;
                    *dP++ = *(long *) &texInfoP[texID].tex01;
                    printf("tex01:%08X%08X\n", *(dP - 1) >> 32, *(dP - 1) & 0xFFFFFFFFL);
                } else if ((int) gifP->FLG == 0) {
                    long *dP;

                    dP = (long *) tempP;
                    *dP++ = *(long *) &texInfoP[texID].tex01;
                    printf("tex01:%08X%08X\n", *(dP - 1) >> 32, *(dP - 1) & 0xFFFFFFFFL);
                    dP++;
                }
            }

            tempP = &tempP[regsNum * 4];
        }

        tempP = nextP;
    }
}
