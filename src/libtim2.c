// libtim2.c -- sends textures in the TIM2 format, at once or through a drawing list

#include "common.h"

static const u_long giftagAD[2] = { 0x1000000000008000L, 14 };
static ttTIM2_TRANS_INFO *currentInfoP;
static sceGsLoadImage *loadImageP;
static sceGsLoadImage loadImageBuffer[1024];
static ttIMAGE_INFO *imageInfoP;
static ttIMAGE_INFO imageInfoBuffer[1024];

/*
================
ttDumpTIM2_INFO
================
*/
static void ttDumpTIM2_INFO(ttTIM2_INFO *infoP)
{
    unsigned int *dP;
    int i;
    int j;

    dP = (unsigned int *) infoP;
    for (i = 0; i < 13U; i++) {
        for (j = 0; j < 4; j++) {
            printf("%08x_", *dP++);
        }
        printf("\n");
    }
}

/*
================
ttSendTIM2Picture
================
*/
void ttSendTIM2Picture(TIM2_PICTUREHEADER *phP, unsigned int BASE_TBP, unsigned int BASE_CBP, ttTIM2_INFO *infoP)
{
    ttSendTIM2Picture2(phP, BASE_TBP, BASE_CBP, (long) infoP, 1);
}

/*
================
ttSendTIM2Picture2

flag 0 only computes the registers and sends nothing.
================
*/
void ttSendTIM2Picture2(TIM2_PICTUREHEADER *phP, unsigned int BASE_TBP, unsigned int BASE_CBP, ttTIM2_INFO *infoP,
        int flag)
{
    unsigned char g_bMipmapLv;
    unsigned int g_nTexSizeW;
    unsigned int g_nTexSizeH;
    sceGsTex0 g_GsTex0;

    infoP->tex01addr = 6;
    infoP->tex01e0addr = 6;
    infoP->tex01e1addr = 6;
    infoP->tex11addr = 20;
    infoP->texaaddr = 59;
    infoP->fba1addr = 74;
    infoP->fba2addr = 75;
    infoP->pabeaddr = 73;
    infoP->texclutaddr = 28;
    infoP->miptbp1addr = 52;
    infoP->miptbp2addr = 54;
    infoP->clamp1addr = 8;
    infoP->clamp2addr = 9;

    if (flag) {
        Tim2LoadPicture(phP, BASE_TBP, BASE_CBP);
    } else {
        int cpsm;

        if ((phP->ClutType & 0x3F & 0xFF) == 1) {
            cpsm = 2;
        } else if ((phP->ClutType & 0x3F & 0xFF) == 2) {
            cpsm = 1;
        } else {
            cpsm = 0;
        }
        ((sceGsTex0 *) &phP->GsTex0)->CPSM = cpsm;
        ((sceGsTex0 *) &phP->GsTex0)->CSM = 0;
        ((sceGsTex0 *) &phP->GsTex0)->CSA = 0;
        ((sceGsTex0 *) &phP->GsTex0)->CLD = 1;
    }

    infoP->tex01 = g_GsTex0 = *(sceGsTex0 *) &phP->GsTex0;

    g_nTexSizeW = phP->ImageWidth;
    g_nTexSizeH = phP->ImageHeight;

    infoP->tex01.TW = g_GsTex0.TW = GetLog2(g_nTexSizeW);
    infoP->tex01.TH = g_GsTex0.TH = GetLog2(g_nTexSizeH);

    *(long *) &infoP->fba1 = (unsigned int) ((phP->GsTexaFbaPabe & ~0x7FFFFFFF) >> 31);
    *(long *) &infoP->fba2 = (unsigned int) ((phP->GsTexaFbaPabe & ~0x7FFFFFFF) >> 31);

    *(long *) &infoP->pabe = (unsigned int) ((phP->GsTexaFbaPabe & 0x40000000) >> 30);
    *(long *) &infoP->texa = (unsigned int) (phP->GsTexaFbaPabe & 0xFF)
            | ((long) (unsigned int) ((phP->GsTexaFbaPabe & 0x8000) >> 15) << 15)
            | (((phP->GsTexaFbaPabe & 0xFF00000000L) >> 32) << 32);

    *(long *) &infoP->clamp1 = 0;
    *(long *) &infoP->clamp2 = 0;

    g_bMipmapLv = phP->MipMapTextures - 1;
    if (g_bMipmapLv) {
        TIM2_MIPMAPHEADER *pm;

        pm = (TIM2_MIPMAPHEADER *) (phP + 1);
        *(long *) &infoP->miptbp1 = pm->GsMiptbp1;
        *(long *) &infoP->miptbp2 = pm->GsMiptbp2;
    } else {
        *(long *) &infoP->miptbp1 = 0;
        *(long *) &infoP->miptbp2 = 0;
    }

    *(long *) &infoP->tex11 = 1;

    FlushTextureCache();
}

/*
================
ttSendTIM2S

Sends all pictures of a file, one behind the other in the drawing hardware's memory. Returns their number.
================
*/
int ttSendTIM2S(u_long128 *tim2P, unsigned int *tbpP, unsigned int *cbpP, ttTIM2_INFO *infoP)
{
    int i;
    unsigned int pictures;
    TIM2_PICTUREHEADER *phP;
    unsigned int cbp;
    unsigned int tbp;

    tbp = *tbpP;
    cbp = *cbpP;

    if (!Tim2CheckFileHeaer(tim2P)) {
        printf("error\n");
        exit(0);
    }

    pictures = ((TIM2_FILEHEADER *) tim2P)->Pictures;

    for (i = 0; i < pictures; i++, infoP++) {
        phP = Tim2GetPictureHeader(tim2P, i);
        if (!phP) {
            printf("error\n");
            exit(0);
        } else {
            ttSendTIM2Picture(phP, tbp, cbp, infoP);

            if (tbp != 0xFFFFFFFF || cbp != 0xFFFFFFFF) {
                ttApplyBasePointer(phP, &tbp, &cbp);
            }
        }
    }

    *tbpP = tbp;
    *cbpP = cbp;

    return pictures;
}

/*
================
ttInitTexTrans

Empties the tables of the pictures that are to be sent.
================
*/
void ttInitTexTrans(void)
{
    loadImageP = loadImageBuffer;
    imageInfoP = imageInfoBuffer;
}

/*
================
Tim2LoadImage2

Notes a picture for ttTIM2Add2OT instead of sending it.
================
*/
static void Tim2LoadImage2(int psm, u_int tbp, int tbw, int w, int h, u_long128 *pImage)
{
    int i;
    int l;
    int n;
    u_long128 *p;

    switch (psm) {
    case 0:
    case 48:
        n = w * 4;
        break;
    case 1:
    case 49:
        n = w * 3;
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        n = w * 2;
        break;
    case 19:
    case 27:
        n = w;
        break;
    case 20:
    case 36:
    case 44:
        n = w / 2;
        break;
    default:
        return;
    }

    l = 524224 / n;

    for (i = 0; i < h; i += l) {
        p = (u_long128 *) ((int) pImage + n * i);
        if (h < i + l) {
            l = h - i;
        }

        sceGsSetDefLoadImage(loadImageP, tbp, tbw, psm, 0, i, w, l);
        FlushCache(0);

        imageInfoP->imageP = p;
        imageInfoP->imageSize = (int) loadImageP->giftag1.NLOOP;
        imageInfoP++;
        loadImageP++;
        currentInfoP->imageNum++;
    }

    return;
}

/*
================
Tim2LoadPicture2

The same as Tim2LoadPicture, but notes everything for a drawing list.
================
*/
static unsigned int Tim2LoadPicture2(TIM2_PICTUREHEADER *ph, unsigned int tbp, unsigned int cbp)
{
    int i;

    if (ph->ImageType != 1 && ph->ImageType != 2 && ph->ImageType != 3 && ph->ImageType != 5 && ph->ImageType != 4) {
        printf("unknown TIM2-ID found I:%d C:%d\n", ph->ImageType, ph->ClutType);
        return 0;
    }

    if (ph->ClutType) {
        u_long128 *pClut;
        int cpsm;

        if ((ph->ClutType & 0x3F & 0xFF) == 1) {
            cpsm = 2;
        } else if ((ph->ClutType & 0x3F & 0xFF) == 2) {
            cpsm = 1;
        } else {
            cpsm = 0;
        }
        ((sceGsTex0 *) &ph->GsTex0)->CPSM = cpsm;
        ((sceGsTex0 *) &ph->GsTex0)->CSM = 0;
        ((sceGsTex0 *) &ph->GsTex0)->CSA = 0;
        ((sceGsTex0 *) &ph->GsTex0)->CLD = 1;

        if (cbp == 0xFFFFFFFF) {
            cbp = ((sceGsTex0 *) &ph->GsTex0)->CBP;
        } else {
            ((sceGsTex0 *) &ph->GsTex0)->CBP = cbp;
        }

        pClut = (u_long128 *) ((int) (ph->HeaderSize + (int) ph) + ph->ImageSize);

        switch ((ph->ClutType << 8) | ph->ImageType) {
        case 0x4104:    // 16 colours of 16, 24 or 32 bits, sorted
        case 0x4204:
        case 0x4304:
            Tim2LoadImage2(cpsm, cbp, 1, 16, (ph->ClutColors / 16) & 0xFFFF, pClut);
            break;
        case 0x0105:    // 256 colours, in the order that the drawing chip stores them in
        case 0x0205:
        case 0x0305:
            Tim2LoadImage2(cpsm, cbp, 1, 16, (ph->ClutColors / 16) & 0xFFFF, pClut);
            break;
        case 0x0104:    // 16 colours
        case 0x0204:
        case 0x0304:
        case 0x8104:    // 16 colours in one row
        case 0x8204:
        case 0x8304:
        case 0x8105:    // 256 colours in one row
        case 0x8205:
        case 0x8305:
            for (i = 0; i < ((ph->ClutColors >> 4) & 0xFFFF); i++) {
                sceGsSetDefLoadImage(loadImageP, cbp, 1, cpsm, (i & 1) * 8, (i >> 1) * 2, 8, 2);
                FlushCache(0);

                imageInfoP->imageP = pClut;
                imageInfoP->imageSize = (int) loadImageP->giftag1.NLOOP;
                imageInfoP++;
                loadImageP++;
                currentInfoP->imageNum++;

                if ((ph->ClutType & 0x3F & 0xFF) == 1) {
                    pClut += 2;
                } else if ((ph->ClutType & 0x3F & 0xFF) == 2) {
                    pClut += 3;
                } else {
                    pClut += 4;
                }
            }
            break;
        default:
            printf("Illegal clut and texture combination. (%02X,%02X)\n", ph->ClutType, ph->ImageType);
            break;
        }
    }

    if (ph->MipMapTextures) {
        static const int psmtbl[5] = { 2, 1, 0, 20, 19 };
        int psm;
        u_long128 *pImage;
        int w;
        int h;
        int tbw;

        psm = psmtbl[ph->ImageType - 1];
        ((sceGsTex0 *) &ph->GsTex0)->PSM = psm;

        w = ph->ImageWidth;
        h = ph->ImageHeight;

        pImage = (u_long128 *) ((int) ph + ph->HeaderSize);

        if (tbp == 0xFFFFFFFF) {
            tbp = ((sceGsTex0 *) &ph->GsTex0)->TBP0;
            tbw = ((sceGsTex0 *) &ph->GsTex0)->TBW;

            Tim2LoadImage2(psm, tbp, tbw, w, h, pImage);
        } else {
            tbw = Tim2CalcBufWidth(psm, w);

            ((sceGsTex0 *) &ph->GsTex0)->TBP0 = tbp;
            ((sceGsTex0 *) &ph->GsTex0)->TBW = tbw;
            Tim2LoadImage2(psm, tbp, tbw, w, h, pImage);
            tbp += Tim2CalcBufSize(psm, w, h);
        }

        if (ph->MipMapTextures >= 2U) {
            TIM2_MIPMAPHEADER *pm;

            pm = (TIM2_MIPMAPHEADER *) (ph + 1);

            if (tbp != 0xFFFFFFFF) {
                pm->GsMiptbp1 = 0;
                pm->GsMiptbp2 = 0;
            }

            pImage = (u_long128 *) ((int) ph + ph->HeaderSize);

            for (i = 1; ph->MipMapTextures > i; i++) {
                w /= 2;
                h /= 2;

                pImage = (u_long128 *) ((int) pImage + pm->MMImageSize[i - 1]);
                if (tbp == 0xFFFFFFFF) {
                    int miptbp;

                    if (i < 4) {
                        miptbp = (pm->GsMiptbp1 >> ((i - 1) * 20)) & 0x3FFF;
                        tbw = (pm->GsMiptbp1 >> ((i - 1) * 20 + 14)) & 0x3F;
                    } else {
                        miptbp = (pm->GsMiptbp2 >> ((i - 4) * 20)) & 0x3FFF;
                        tbw = (pm->GsMiptbp2 >> ((i - 4) * 20 + 14)) & 0x3F;
                    }
                    Tim2LoadImage2(psm, miptbp, tbw, w, h, pImage);
                } else {
                    tbw = Tim2CalcBufWidth(psm, w);
                    if (i < 4) {
                        pm->GsMiptbp1 |= (long) tbp << ((i - 1) * 20);
                        pm->GsMiptbp1 |= (long) tbw << ((i - 1) * 20 + 14);
                    } else {
                        pm->GsMiptbp2 |= (long) tbp << ((i - 4) * 20);
                        pm->GsMiptbp2 |= (long) tbw << ((i - 4) * 20 + 14);
                    }
                    Tim2LoadImage2(psm, tbp, tbw, w, h, pImage);
                    tbp += Tim2CalcBufSize(psm, w, h);
                }
            }
        }
    }
    return tbp;
}

/*
================
ttSetTIM2TransInfo
================
*/
void ttSetTIM2TransInfo(ttTIM2_TRANS_INFO *transInfoP, unsigned int BASE_TBP, unsigned int BASE_CBP, ttTIM2_INFO *infoP)
{
    unsigned char g_bMipmapLv;
    unsigned int g_nTexSizeW;
    unsigned int g_nTexSizeH;
    sceGsTex0 g_GsTex0;

    currentInfoP = transInfoP;

    transInfoP->imageTopP = imageInfoP;
    transInfoP->loadImageP = loadImageP;
    transInfoP->imageNum = 0;

    infoP->tex01addr = 6;
    infoP->tex01e0addr = 6;
    infoP->tex01e1addr = 6;
    infoP->tex11addr = 20;
    infoP->texaaddr = 59;
    infoP->fba1addr = 74;
    infoP->fba2addr = 75;
    infoP->pabeaddr = 73;
    infoP->texclutaddr = 28;
    infoP->miptbp1addr = 52;
    infoP->miptbp2addr = 54;
    infoP->clamp1addr = 8;
    infoP->clamp2addr = 9;

    Tim2LoadPicture2(transInfoP->pictHeaderP, BASE_TBP, BASE_CBP);

    infoP->tex01 = g_GsTex0 = *(sceGsTex0 *) &transInfoP->pictHeaderP->GsTex0;

    g_nTexSizeW = transInfoP->pictHeaderP->ImageWidth;
    g_nTexSizeH = transInfoP->pictHeaderP->ImageHeight;

    infoP->tex01.TW = g_GsTex0.TW = GetLog2(g_nTexSizeW);
    infoP->tex01.TH = g_GsTex0.TH = GetLog2(g_nTexSizeH);

    *(long *) &infoP->fba1 = (unsigned int) ((transInfoP->pictHeaderP->GsTexaFbaPabe & ~0x7FFFFFFF) >> 31);
    *(long *) &infoP->fba2 = (unsigned int) ((transInfoP->pictHeaderP->GsTexaFbaPabe & ~0x7FFFFFFF) >> 31);

    *(long *) &infoP->pabe = (unsigned int) ((transInfoP->pictHeaderP->GsTexaFbaPabe & 0x40000000) >> 30);
    *(long *) &infoP->texa = (unsigned int) (transInfoP->pictHeaderP->GsTexaFbaPabe & 0xFF)
            | ((long) (unsigned int) ((transInfoP->pictHeaderP->GsTexaFbaPabe & 0x8000) >> 15) << 15)
            | (((transInfoP->pictHeaderP->GsTexaFbaPabe & 0xFF00000000L) >> 32) << 32);

    *(long *) &infoP->clamp1 = 0;
    *(long *) &infoP->clamp2 = 0;

    g_bMipmapLv = transInfoP->pictHeaderP->MipMapTextures - 1;
    if (g_bMipmapLv) {
        TIM2_MIPMAPHEADER *pm;

        pm = (TIM2_MIPMAPHEADER *) (transInfoP->pictHeaderP + 1);
        *(long *) &infoP->miptbp1 = pm->GsMiptbp1;
        *(long *) &infoP->miptbp2 = pm->GsMiptbp2;
    } else {
        *(long *) &infoP->miptbp1 = 0;
        *(long *) &infoP->miptbp2 = 0;
    }
}

/*
================
ttLoadTIM2S
================
*/
int ttLoadTIM2S(unsigned char *filenameP, unsigned int *tbpP, unsigned int *cbpP, ttTIM2_INFO *infoP)
{
    u_long128 *tim2P;
    unsigned int tbp;
    unsigned int cbp;
    unsigned int pictures;

    tbp = *tbpP;
    cbp = *cbpP;

    tim2P = ttReadFile(filenameP);    // RULE-EXCEPTION: R25, the original calls ttReadFile without its second argument
    pictures = ttSendTIM2S(tim2P, &tbp, &cbp, infoP);

    *tbpP = tbp;
    *cbpP = cbp;

    ttFree(tim2P);

    return pictures;
}

/*
================
ttMakeTIM2Env
================
*/
void ttMakeTIM2Env(ttTIM2_INFO *infoP, ttTIM2_ENV *envP)
{
    u_int *dp;
    sceVif1Packet packet;
    u_int g_nClutNo = 0;

    dp = (u_int *) envP;

    sceVif1PkInit(&packet, (u_long128 *) dp);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);
    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);

    if ((int) infoP->tex01.PSM == 20) {
        sceGsTex0 Load;
        sceGsTex0 Change;

        Load = infoP->tex01;
        Load.PSM = 19;
        Load.CBP = (unsigned int) (Load.CBP + (g_nClutNo >> 4));
        Load.CSA = 0;
        Load.CLD = 1;

        Change = infoP->tex01;
        Change.CBP = (unsigned int) (Change.CBP + (g_nClutNo >> 4));
        Change.CSA = (unsigned int) (g_nClutNo & 0xF);
        Change.CLD = 0;

        infoP->tex01e0 = Load;

        infoP->tex01e1 = Change;
    } else {
        sceGsTex0 t0;

        t0 = infoP->tex01;
        t0.CBP = (unsigned int) (t0.CBP + g_nClutNo * 4);

        infoP->tex01e0 = t0;
        infoP->tex01e1 = t0;
    }

    *(ttTIM2_INFO *) packet.pCurrent = *infoP;
    sceVif1PkReserve(&packet, 52);

    sceVif1PkCloseGifTag(&packet);
    sceVif1PkCloseDirectCode(&packet);

    sceVif1PkTerminate(&packet);

    envP->info.tex01.TFX = envP->info.tex01e1.TFX = 1;
    envP->info.tex01.TCC = envP->info.tex01e1.TCC = 1;
    envP->info.tex11.MMAG = 0;

    FlushCache(0);
}

/*
================
ttMakeTIM2TexEnv
================
*/
void ttMakeTIM2TexEnv(ttTIM2_INFO *infoP, sceGsTexEnv *envP)
{
    envP->texflushaddr = 63;
    envP->tex01 = infoP->tex01;
    envP->tex01addr = 6;
    envP->tex11 = infoP->tex11;
    envP->tex11addr = 20;

    envP->clamp1addr = 8;
}

/*
================
ttMakeTIM2MinEnv
================
*/
void ttMakeTIM2MinEnv(ttTIM2_INFO *infoP, ttTIM2_MIN_ENV *envP)
{
    u_int *dp;
    sceVif1Packet packet;

    dp = (u_int *) envP;

    sceVif1PkInit(&packet, (u_long128 *) dp);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);
    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);

    sceVif1PkAddGsData(&packet, *(unsigned long *) &infoP->tex01);
    sceVif1PkAddGsData(&packet, 6);
    sceVif1PkAddGsData(&packet, *(unsigned long *) &infoP->tex11);
    sceVif1PkAddGsData(&packet, 20);

    sceVif1PkCloseGifTag(&packet);
    sceVif1PkCloseDirectCode(&packet);

    sceVif1PkTerminate(&packet);

    FlushCache(0);
}

/*
================
ttDumpTIM2PictureHeader
================
*/
void ttDumpTIM2PictureHeader(TIM2_PICTUREHEADER *phP)
{
    if (phP->ImageType != 1 && phP->ImageType != 2 && phP->ImageType != 3 && phP->ImageType != 5
            && phP->ImageType != 4) {
        printf("unknown TIM2-ID found I:%d C:%d\n", phP->ImageType, phP->ClutType);
    } else {
        printf("TotalSize =0x%08x\n", phP->TotalSize);
        printf("ClutSize       =0x%08x\n", phP->ClutSize);
        printf("ImageSize      =0x%08x\n", phP->ImageSize);
        printf("HeaderSize     =0x%04x\n", phP->HeaderSize);
        printf("ClutColors     =0x%04x\n", phP->ClutColors);
        printf("PictFormat     =0x%02x\n", phP->PictFormat);
        printf("MipMapTextures =0x%02x\n", phP->MipMapTextures);
        printf("ClutType       =0x%02x", phP->ClutType);
        switch (phP->ClutType & 0x3F & 0xFF) {
        case 0:
            printf("(no clut. ");
            break;
        case 1:
            printf("(16bit clut. ");
            break;
        case 2:
            printf("(24bit clut. ");
            break;
        case 3:
            printf("(32bit clut. ");
            break;
        }
        if (phP->ClutType & 0x40 & 0xFF) {
            printf("narabikae. ");
        }
        if (phP->ClutType & 0x80 & 0xFF) {
            printf("CSM2.)\n");
        } else {
            printf("CSM1.)\n");
        }

        printf("ImageType      =0x%02x", phP->ImageType);
        switch (phP->ImageType & 0x3F & 0xFF) {
        case 1:
            printf("(direct 16.)\n");
            break;
        case 2:
            printf("(direct 24.)\n");
            break;
        case 3:
            printf("(direct 32.)\n");
            break;
        case 4:
            printf("(index 4.)\n");
            break;
        case 5:
            printf("(index 8.)\n");
            break;
        }
        printf("ImageWidth     =0x%04x\n", phP->ImageWidth);
        printf("ImageHeight    =0x%04x\n", phP->ImageHeight);
        printf("GsTex0         =0x%08x", (int) ((phP->GsTex0 >> 32) & 0xFFFFFFFFL));
        printf("%08x\n", (int) (phP->GsTex0 & 0xFFFFFFFFL));
        printf("GsTex1         =0x%08x", (int) ((phP->GsTex1 >> 32) & 0xFFFFFFFFL));
        printf("%08x\n", (int) (phP->GsTex1 & 0xFFFFFFFFL));
        printf("GsTexaFbaPabe  =0x%08x\n", phP->GsTexaFbaPabe);
        printf("GsTexClut      =0x%08x\n", phP->GsTexClut);
        printf("--\n");
    }
}

/*
================
ttDumpTIM2FileHeader
================
*/
void ttDumpTIM2FileHeader(TIM2_FILEHEADER *fhP)
{
    printf("FileId = %c", fhP->FileId[0]);
    printf("%c", fhP->FileId[1]);
    printf("%c", fhP->FileId[2]);
    printf("%c\n", fhP->FileId[3]);
    printf("FormatVersion = 0x%02x\n", fhP->FormatVersion);
    printf("FormatId = 0x%02x", fhP->FormatId);
    if (fhP->FormatId == 0) {
        printf("(16byte alignment.)\n");
    } else {
        printf("(128byte alignment.)\n");
    }
    printf("Pictures = 0x%04x\n", fhP->Pictures);
    printf("--\n");
}
