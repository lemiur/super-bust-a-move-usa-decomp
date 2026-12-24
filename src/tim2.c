// tim2.c -- the TIM2 texture format. The first part is Sony's sample code

#include "common.h"

static void Tim2LoadImage(int psm, u_int tbp, int tbw, int w, int h, u_long128 *pImage);

static const u_long giftagAD[2] = { 0x1000000000008000L, 14 };
static char GifPktbuf[65536];

/*
================
Tim2CheckFileHeaer

Returns 1 for a TIM2 file, 2 for a CLUT2 file and 0 for others.
================
*/
int Tim2CheckFileHeaer(void *pTim2)
{
    TIM2_FILEHEADER *pFileHdr = pTim2;
    int i;

    if (pFileHdr->FileId[0] == 'T' || pFileHdr->FileId[1] == 'I' || pFileHdr->FileId[2] == 'M'
            || pFileHdr->FileId[3] == '2') {
        i = 1;
    } else if (pFileHdr->FileId[0] == 'C' || pFileHdr->FileId[1] == 'L' || pFileHdr->FileId[2] == 'T'
            || pFileHdr->FileId[3] == '2') {
        i = 2;
    } else {
        printf("Tim2CheckFileHeaer: TIM2 is broken %02X,%02X,%02X,%02X\n", pFileHdr->FileId[0], pFileHdr->FileId[1],
                pFileHdr->FileId[2], pFileHdr->FileId[3]);

        return 0;
    }

    if (pFileHdr->FormatVersion != 3
            && (pFileHdr->FormatVersion != 4 || (pFileHdr->FormatId && pFileHdr->FormatId != 1))) {
        printf("Tim2CheckFileHeaer: TIM2 is broken (2)\n");
        return 0;
    }
    return 1;
}

/*
================
Tim2GetPictureHeader

The header of picture imgno, or NULL.
================
*/
TIM2_PICTUREHEADER *Tim2GetPictureHeader(void *p, int imgno)
{
    TIM2_FILEHEADER *pFileHdr = p;
    TIM2_PICTUREHEADER *pPictHdr;
    int i;

    if (pFileHdr->Pictures <= imgno) {
        printf("Tim2GetPictureHeader: Illegal image no. ptr:%p\n", p);
        return NULL;
    }

    if (pFileHdr->FormatId == 0) {
        pPictHdr = (TIM2_PICTUREHEADER *) ((int) p + 16);
    } else {
        pPictHdr = (TIM2_PICTUREHEADER *) ((int) p + 128);
    }

    for (i = 0; i < imgno; i++) {
        pPictHdr = (TIM2_PICTUREHEADER *) ((int) pPictHdr + pPictHdr->TotalSize);
    }
    return pPictHdr;
}

/*
================
Tim2IsClut2

Whether the file has only a palette.
================
*/
int Tim2IsClut2(TIM2_PICTUREHEADER *ph)
{
    if (ph->MipMapTextures == 0) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
Tim2GetUserSpace
================
*/
void *Tim2GetUserSpace(TIM2_PICTUREHEADER *ph, int *pSize)
{
    void *pUserSpace;
    static const char mmsize[] = { 48, 48, 80, 80, 80, 96, 96, 96 };

    if (ph->HeaderSize == mmsize[ph->MipMapTextures]) {
        if (pSize) {
            *pSize = 0;
        }
        return NULL;
    }

    pUserSpace = (void *) ((int) ph + mmsize[ph->MipMapTextures]);
    if (pSize) {
        TIM2_EXHEADER *pExHdr;

        pExHdr = pUserSpace;
        if (pExHdr->ExHeaderId[0] != 101 || pExHdr->ExHeaderId[1] != 88 || pExHdr->ExHeaderId[2] != 116
                || pExHdr->ExHeaderId[3]) {
            *pSize = ph->HeaderSize - mmsize[ph->MipMapTextures];
        } else {
            *pSize = pExHdr->UserSpaceSize;
        }
    }
    return pUserSpace;
}

/*
================
Tim2GetUserData
================
*/
void *Tim2GetUserData(TIM2_PICTUREHEADER *ph, int *pSize)
{
    void *pUserSpace;
    TIM2_EXHEADER *pExHdr;

    pUserSpace = Tim2GetUserSpace(ph, pSize);
    if (!pUserSpace) {
        return NULL;
    }

    pExHdr = pUserSpace;
    if (pExHdr->ExHeaderId[0] != 101 || pExHdr->ExHeaderId[1] != 88 || pExHdr->ExHeaderId[2] != 116
            || pExHdr->ExHeaderId[3]) {
        return pUserSpace;
    }

    if (pSize) {
        *pSize = pExHdr->UserDataSize;
    }
    return (void *) ((int) pUserSpace + 16);
}

/*
================
Tim2GetComment
================
*/
char *Tim2GetComment(TIM2_PICTUREHEADER *ph)
{
    void *pUserSpace;
    TIM2_EXHEADER *pExHdr;

    pUserSpace = Tim2GetUserSpace(ph, NULL);
    if (!pUserSpace) {
        return NULL;
    }

    pExHdr = pUserSpace;
    if (pExHdr->ExHeaderId[0] != 101 || pExHdr->ExHeaderId[1] != 88 || pExHdr->ExHeaderId[2] != 116
            || pExHdr->ExHeaderId[3]) {
        return NULL;
    }

    if (pExHdr->UserSpaceSize == pExHdr->UserDataSize + 16) {
        return NULL;
    }

    return (char *) ((int) pUserSpace + 16 + pExHdr->UserDataSize);
}

/*
================
Tim2GetImage
================
*/
void *Tim2GetImage(TIM2_PICTUREHEADER *ph, int mipmap)
{
    void *pImage;
    TIM2_MIPMAPHEADER *pm;
    int i;

    if (ph->MipMapTextures <= mipmap) {
        return NULL;
    }

    pImage = (void *) ((int) ph + ph->HeaderSize);
    if (ph->MipMapTextures == 1) {
        return pImage;
    }

    pm = (TIM2_MIPMAPHEADER *) (ph + 1);
    for (i = 0; i < mipmap; i++) {
        pImage = (void *) ((int) pImage + pm->MMImageSize[i]);
    }
    return pImage;
}

/*
================
Tim2GetClut
================
*/
void *Tim2GetClut(TIM2_PICTUREHEADER *ph)
{
    void *pClut;

    if (ph->ClutColors == 0) {
        pClut = NULL;
    } else {
        pClut = (void *) ((int) (ph->HeaderSize + (int) ph) + ph->ImageSize);
    }
    return pClut;
}

/*
================
Tim2LoadPicture

Sends a picture and its palette. Returns the address behind the picture.
================
*/
unsigned int Tim2LoadPicture(TIM2_PICTUREHEADER *ph, unsigned int tbp, unsigned int cbp)
{
    int i;

    if (ph->ImageType != 1 && ph->ImageType != 2 && ph->ImageType != 3 && ph->ImageType != 5 && ph->ImageType != 4) {
        printf("unknown TIM2-ID found I:%d C:%d\n", ph->ImageType, ph->ClutType);
        return 0;
    }

    if (ph->ClutType) {
        sceGsLoadImage li;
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
        case 0x0105:    // 256 colours, in the order that the drawing chip stores them in
        case 0x0205:
        case 0x0305:
            Tim2LoadImage(cpsm, cbp, 1, 16, (ph->ClutColors / 16) & 0xFFFF, pClut);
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
                sceGsSetDefLoadImage(&li, cbp, 1, cpsm, (i & 1) * 8, (i >> 1) * 2, 8, 2);
                FlushCache(0);
                sceGsExecLoadImage(&li, pClut);
                sceGsSyncPath(0, 0);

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

            Tim2LoadImage(psm, tbp, tbw, w, h, pImage);
        } else {
            tbw = Tim2CalcBufWidth(psm, w);

            ((sceGsTex0 *) &ph->GsTex0)->TBP0 = tbp;
            ((sceGsTex0 *) &ph->GsTex0)->TBW = tbw;
            Tim2LoadImage(psm, tbp, tbw, w, h, pImage);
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
                    Tim2LoadImage(psm, miptbp, tbw, w, h, pImage);
                } else {
                    tbw = Tim2CalcBufWidth(psm, w);
                    if (i < 4) {
                        pm->GsMiptbp1 |= (long) tbp << ((i - 1) * 20);
                        pm->GsMiptbp1 |= (long) tbw << ((i - 1) * 20 + 14);
                    } else {
                        pm->GsMiptbp2 |= (long) tbp << ((i - 4) * 20);
                        pm->GsMiptbp2 |= (long) tbw << ((i - 4) * 20 + 14);
                    }
                    Tim2LoadImage(psm, tbp, tbw, w, h, pImage);
                    tbp += Tim2CalcBufSize(psm, w, h);
                }
            }
        }
    }
    return tbp;
}

/*
================
Tim2LoadImage
================
*/
static void Tim2LoadImage(int psm, u_int tbp, int tbw, int w, int h, u_long128 *pImage)
{
    sceGsLoadImage li;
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

        sceGsSetDefLoadImage(&li, tbp, tbw, psm, 0, i, w, l);
        FlushCache(0);
        sceGsExecLoadImage(&li, p);
        sceGsSyncPath(0, 0);
    }

    return;
}

/*
================
Tim2CalcBufWidth
================
*/
int Tim2CalcBufWidth(int psm, int w)
{
    switch (psm) {
    case 0:
    case 1:
    case 2:
    case 10:
    case 27:
    case 36:
    case 44:
    case 48:
    case 49:
    case 50:
    case 58:
        return (w + 63) / 64;
    case 19:
    case 20:
        w = (w + 63) / 64;
        if (w & 1) {
            w++;
        }

        return w;
    }
    return 0;
}

/*
================
xlogn
================
*/
static int xlogn(unsigned int d)
{
    int r = 1;

    if (d < 2) {
        return 0;
    }
    d--;
    while ((d >>= 1) != 0) {
        r++;
    }
    return r;
}

/*
================
ipow
================
*/
static int ipow(int base, int d)
{
    int r = 1;

    while (d--) {
        r *= base;
    }
    return r;
}

static const char blk32[] = {
    0, 1, 4, 5, 16, 17, 20, 21, 2, 3, 6, 7, 18, 19, 22, 23, 8, 9, 12, 13, 24, 25, 28, 29, 10, 11, 14, 15, 26, 27,
    30, 31
};

static const char blk32Z[] = {
    24, 25, 28, 29, 8, 9, 12, 13, 26, 27, 30, 31, 10, 11, 14, 15, 15, 17, 20, 21, 0, 1, 4, 5, 18, 19, 22, 23, 2, 3,
    6, 7
};

static const char blk16[] = {
    0, 2, 8, 10, 1, 3, 9, 11, 4, 6, 12, 14, 5, 7, 13, 15, 16, 18, 24, 26, 17, 19, 25, 27, 20, 22, 28, 30, 21, 23,
    29, 31
};

static const char blk16S[] = {
    0, 2, 16, 18, 1, 3, 17, 19, 8, 10, 24, 26, 9, 11, 25, 27, 4, 6, 20, 22, 5, 7, 21, 23, 12, 14, 28, 30, 13, 15,
    29, 31
};

static const char blk16Z[] = {
    16, 18, 24, 26, 17, 19, 25, 27, 20, 22, 28, 30, 21, 24, 29, 31, 0, 2, 8, 10, 1, 3, 9, 11, 4, 6, 12, 14, 5, 7,
    13, 15
};

static const char blk16ZS[] = {
    16, 18, 0, 2, 17, 19, 1, 3, 24, 26, 8, 10, 25, 27, 9, 11, 20, 22, 4, 6, 21, 24, 5, 7, 28, 30, 12, 14, 29, 31,
    13, 15
};

/*
================
Tim2CalcBufSize

The size of a picture in the drawing hardware's memory, in units of 64 words.
================
*/
int Tim2CalcBufSize(int psm, int w, int h)
{
    int x;
    int y;
    int ps_w;
    int ps_h;
    int bs_w;
    int bs_h;
    int reservedPage;
    char *bp;
    int lastBlock;

    if (w == 0 || h == 0) {
        return 0;
    }

    switch (psm) {
    case 20:
        ps_w = 128;
        ps_h = 128;
        bs_w = 32;
        bs_h = 16;
        break;
    case 19:
        ps_w = 128;
        ps_h = 64;
        bs_w = 16;
        bs_h = 16;
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        ps_w = 64;
        ps_h = 64;
        bs_w = 16;
        bs_h = 8;
        break;
    case 0:
    case 1:
    case 48:
    case 49:
        ps_w = 64;
        ps_h = 32;
        bs_w = 8;
        bs_h = 8;
        break;
    }

    switch (psm) {
    case 20:
        bp = blk16;
        break;
    case 19:
        bp = blk32;
        break;
    case 2:
        bp = blk16;
        break;
    case 10:
        bp = blk16S;
        break;
    case 50:
        bp = blk16Z;
        break;
    case 58:
        bp = blk16ZS;
        break;
    case 0:
    case 1:
        bp = blk32;
        break;
    case 48:
    case 49:
        bp = blk32Z;
        break;
    }

    reservedPage = (w + ps_w - 1) / ps_w * ((h + ps_h - 1) / ps_h) - 1;

    w %= ps_w;
    h %= ps_h;

    if (w == 0 && h == 0) {
        return (reservedPage + 1) * 32;
    } else {
        w = (w + ps_w - 1) % ps_w / bs_w;
        h = (h + ps_h - 1) % ps_h / bs_h;

        lastBlock = 0;

        for (y = 0; y <= h; y++) {
            for (x = 0; x <= w; x++) {
                int nowBlock;

                if ((nowBlock = bp[ps_w / bs_w * y + x]) > lastBlock) {
                    lastBlock = nowBlock;
                }
            }
        }

        return reservedPage * 32 + lastBlock + 1;
    }
}

/*
================
FlushTextureCache
================
*/
void FlushTextureCache(void)
{
    sceGifPacket g_PkGif;
    unsigned long giftagAD[2] = { 0x1000000000008000L, 14 };

    sceGifPkInit(&g_PkGif, (u_long128 *) GifPktbuf);

    sceGifPkReset(&g_PkGif);

    sceGifPkEnd(&g_PkGif, 0, 0, 0);
    sceGifPkOpenGifTag(&g_PkGif, *(u_long128 *) giftagAD);
    sceGifPkAddGsData(&g_PkGif, 0);
    sceGifPkAddGsData(&g_PkGif, 63);
    sceGifPkCloseGifTag(&g_PkGif);

    sceGifPkTerminate(&g_PkGif);

    FlushCache(0);
    sceDmaSend(dmaGif, (void *) ((int) g_PkGif.pBase & 0xFFFFFFF));
    sceDmaSync(dmaGif, 0, 0);
    return;
}

/*
================
GetLog2

Rounds up.
================
*/
int GetLog2(unsigned int n)
{
    int i;

    for (i = 31; i > 0; i--) {
        if ((1 << i) & n) {
            break;
        }
    }
    if (n > 1 << i) {
        i++;
    }
    return i;
}

/*
================
ttSendTIM2
================
*/
void ttSendTIM2(u_long128 *textureP, unsigned int BASE_TBP, unsigned int BASE_CBP, ttTIM2_INFO *infoP)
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

    if (!Tim2CheckFileHeaer(textureP)) {
        printf("TIM2 header broken.\n");
        exit(0);
    } else {
        TIM2_PICTUREHEADER *ph;

        ph = Tim2GetPictureHeader(textureP, 0);
        if (!ph) {
            // nothing under this test in the release
        } else {
            Tim2LoadPicture(ph, BASE_TBP, BASE_CBP);

            infoP->tex01 = g_GsTex0 = *(sceGsTex0 *) &ph->GsTex0;

            g_nTexSizeW = ph->ImageWidth;
            g_nTexSizeH = ph->ImageHeight;

            infoP->tex01.TW = g_GsTex0.TW = GetLog2(g_nTexSizeW);
            infoP->tex01.TH = g_GsTex0.TH = GetLog2(g_nTexSizeH);

            *(long *) &infoP->fba1 = (unsigned int) ((ph->GsTexaFbaPabe & ~0x7FFFFFFF) >> 31);
            *(long *) &infoP->fba2 = (unsigned int) ((ph->GsTexaFbaPabe & ~0x7FFFFFFF) >> 31);

            *(long *) &infoP->pabe = (unsigned int) ((ph->GsTexaFbaPabe & 0x40000000) >> 30);

            *(long *) &infoP->texa = 0x8000008080L;

            g_bMipmapLv = ph->MipMapTextures - 1;
            if (g_bMipmapLv) {
                TIM2_MIPMAPHEADER *pm;

                pm = (TIM2_MIPMAPHEADER *) (ph + 1);
                *(long *) &infoP->miptbp1 = pm->GsMiptbp1;
                *(long *) &infoP->miptbp2 = pm->GsMiptbp2;
            } else {
                *(long *) &infoP->miptbp1 = 0;
                *(long *) &infoP->miptbp2 = 0;
            }

            FlushTextureCache();
        }
    }
    return;
}

/*
================
ttApplyBasePointer

Moves the addresses behind this picture and its palette.
================
*/
void ttApplyBasePointer(TIM2_PICTUREHEADER *phP, unsigned int *tbpP, unsigned int *cbpP)
{
    unsigned int tbp;
    unsigned int cbp;
    int psm;
    int cpsm;

    tbp = *tbpP;
    cbp = *cbpP;

    if (tbp != 0xFFFFFFFF) {
        static const int psmtbl[5] = { 2, 1, 0, 20, 19 };

        psm = psmtbl[phP->ImageType - 1];
        tbp += Tim2CalcBufSize(psm, phP->ImageWidth, phP->ImageHeight);
    }
    if (cbp != 0xFFFFFFFF) {
        if ((phP->ClutType & 0x3F & 0xFF) == 1) {
            cpsm = 2;
        } else if ((phP->ClutType & 0x3F & 0xFF) == 2) {
            cpsm = 1;
        } else {
            cpsm = 0;
        }

        cbp += Tim2CalcBufSize(cpsm, 16, (phP->ClutColors / 16) & 0xFFFF);
    }
    *tbpP = tbp;
    *cbpP = cbp;
}

/*
================
ttLoadTIM2
================
*/
void ttLoadTIM2(unsigned char *filenameP, unsigned int *tbpP, unsigned int *cbpP, ttTIM2_INFO *infoP)
{
    u_long128 *tim2P;
    unsigned int tbp;
    unsigned int cbp;
    TIM2_PICTUREHEADER *phP;

    tbp = *tbpP;
    cbp = *cbpP;

    tim2P = ttReadFile(filenameP);    // RULE-EXCEPTION: R25, the original calls ttReadFile without its second argument

    ttSendTIM2(tim2P, tbp, cbp, infoP);

    phP = Tim2GetPictureHeader(tim2P, 0);
    if (!phP) {
        // nothing under this test in the release
    } else {
        ttApplyBasePointer(phP, tbpP, cbpP);
    }

    ttFree(tim2P);
}
