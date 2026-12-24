// libuseful.c -- builds models for the vector unit, and draws single polygons by path 1

#include "common.h"

static u_long giftagAD[2] = { 0x1000000000008000L, 14 };
static u_long gifTagPrim[2] = { 0x2400000000008000L, 96 };
static u_long gifTagFT3[2] = { 0xA400000000008000L, 0xF531531531L };
static u_long gifTagF3[2] = { 0x6400000000008000L, 0x515151 };
static u_long gifTagFT4[2] = { 0xC400000000008000L, 0x531531531531L };
static u_long gifTagF4[2] = { 0x8400000000008000L, 0x51515151 };
static u_long gifTagLine[2] = { 0x4400000000008000L, 0x5151 };
static u_long gifTagLineT[2] = { 0x6400000000008000L, 0x531531 };
static u_int VIF_UNPACK = 0x6C008000;
static u_int VIF_STCYCL = 0x01000404;
static u_int VIF_MSCNT = 0x17000000;

/*
================
ttMakeDBFormatStrip

Packs a triangle strip for the program of the vector unit, in groups of up to 48 vertices. Bit 0 of flag: with
texture coordinates; bit 1: a colour for each vertex. The memory is the caller's to free.
================
*/
u_int *ttMakeDBFormatStrip(sceVu0FVECTOR *vertexP, sceVu0FVECTOR *normalP, sceVu0FVECTOR *colorP, sceVu0FVECTOR *stP,
        int *indexP, int vert_num, int flag)
{
    u_int *top;
    u_int *buf;
    u_int *buf2;    // unused in the original as well
    int i;
    int j;
    int k;
    int size;
    int size2;
    int data_len;

    size2 = vert_num / 48;

    size2 = size2 * 8 + (size2 + 1) * 4 + vert_num * 4 + 3;
    top = buf = malloc(size2 * 16);

    FlushCache(0);

    buf = (u_int *) ((int) buf | 0x20000000);

    *buf++ = (size2 - 1) * 16;

    *buf++ = 1;
    *buf++ = 0;
    *buf++ = 0;
    data_len = 0;

    if (vert_num > 48) {
        size = 48;
    } else {
        size = vert_num;
    }
    j = k = 0;
    if (flag & 2) {
        j = 1;
    }
    if (flag & 1) {
        k = 1;
    }
    size2 = (j + 2 + k) * size + 3 - j;

    *buf++ = 0;
    *buf++ = 0;
    *buf++ = VIF_STCYCL;

    *buf++ = (size2 << 16) | VIF_UNPACK;
    data_len++;

    i = 0;

    do {
        *buf++ = size2;
        *buf++ = ((flag & 2) >> 1 << 8) | 0x808 | (flag & 1);

        *buf++ = 0;
        *buf++ = 0;
        data_len++;

        if (!(flag & 2)) {
            sceVu0CopyVector((float *) buf, (float *) colorP);
            buf += 4;
            data_len++;
        }

        *buf++ = size | 0x8000;
        if (!(flag & 1)) {
            *buf++ = 0x20064000;

            *buf++ = 65;
        } else {
            *buf++ = 0x300E4000;

            *buf++ = 1042;
        }
        *buf++ = 0;
        data_len++;

        k = i;
        for (j = 0; j < size; j++, k++) {
            sceVu0CopyVector((float *) buf, vertexP[indexP[k]]);
            buf += 4;
            data_len++;
        }
        k = i;

        for (j = 0; j < size; j++, k++) {
            sceVu0CopyVector((float *) buf, normalP[indexP[k]]);
            buf += 4;
            data_len++;
        }
        k = i;

        if (flag & 2) {
            k = i;
            for (j = 0; j < size; j++, k++) {
                sceVu0CopyVector((float *) buf, colorP[indexP[k]]);
                buf += 4;
                data_len++;
            }
        }

        if (flag & 1) {
            k = i;
            for (j = 0; j < size; j++, k++) {
                sceVu0CopyVector((float *) buf, stP[indexP[k]]);
                buf += 4;
                data_len++;
            }
        }

        i += size;

        if (i < vert_num) {
            i -= 2;

            size = vert_num - i;

            if (size > 48) {
                size = 48;
            }
            j = k = 0;
            if (flag & 2) {
                j = 1;
            }
            if (flag & 1) {
                k = 1;
            }
            size2 = (j + 2 + k) * size + 3 - j;

            *buf++ = VIF_MSCNT;
            *buf++ = 0;
            *buf++ = VIF_STCYCL;

            *buf++ = (size2 << 16) | VIF_UNPACK;
            data_len++;
        }
    } while (i < vert_num);

    *buf++ = VIF_MSCNT;
    *buf++ = 0;
    *buf++ = 0;
    *buf++ = 0;
    data_len++;

    *buf++ = 0xFFFFFFFF;
    *buf++ = 0xFFFFFFFF;
    *buf++ = 0xFFFFFFFF;
    *buf++ = 0xFFFFFFFF;
    data_len++;

    *top = data_len << 4;

    return top;
}

/*
================
ttMakeDBFormatTri

The same for single triangles.
================
*/
u_int *ttMakeDBFormatTri(sceVu0FVECTOR *vertexP, sceVu0FVECTOR *normalP, sceVu0FVECTOR *colorP, sceVu0FVECTOR *stP,
        int *indexP, int vert_num, int flag)
{
    u_int *top;
    u_int *buf;
    int i;
    int j;
    int k;
    int size;
    int size2;
    int data_len;

    size2 = vert_num / 48 + 1;

    data_len = 0;

    size2 = vert_num * 12 + size2 * 4 + 3;
    top = buf = malloc(size2 * 16);

    FlushCache(0);

    buf = (u_int *) ((int) buf | 0x20000000);

    *buf++ = (size2 - 1) * 16;

    *buf++ = 1;
    *buf++ = 0;
    *buf++ = 0;

    if (vert_num > 48) {
        size = 48;
    } else {
        size = vert_num;
    }
    j = k = 0;
    if (flag & 2) {
        j = 1;
    }
    if (flag & 1) {
        k = 1;
    }
    size2 = (j + 2 + k) * size + 3 - j;

    *buf++ = 0;
    *buf++ = 0;
    *buf++ = VIF_STCYCL;

    *buf++ = (size2 << 16) | VIF_UNPACK;
    data_len++;

    i = 0;

    do {
        *buf++ = size2;
        *buf++ = ((flag & 2) >> 1 << 8) | 0x608 | (flag & 1);

        *buf++ = 0;
        *buf++ = 0;
        data_len++;

        if (!(flag & 2)) {
            sceVu0CopyVector((float *) buf, (float *) colorP);
            buf += 4;
            data_len++;
        }

        *buf++ = size | 0x8000;
        if (!(flag & 1)) {
            *buf++ = 0x2005C000;

            *buf++ = 65;
        } else {
            *buf++ = 0x300DC000;

            *buf++ = 1042;
        }
        *buf++ = 0;
        data_len++;

        k = i;
        for (j = 0; j < size; j++, k++) {
            sceVu0CopyVector((float *) buf, vertexP[indexP[k]]);
            buf += 4;
            data_len++;
        }

        k = i;
        for (j = 0; j < size; j++, k++) {
            sceVu0CopyVector((float *) buf, normalP[indexP[k]]);
            buf += 4;
            data_len++;
        }

        if (flag & 2) {
            k = i;
            for (j = 0; j < size; j++, k++) {
                sceVu0CopyVector((float *) buf, colorP[indexP[k]]);
                buf += 4;
                data_len++;
            }
        }

        if (flag & 1) {
            k = i;
            for (j = 0; j < size; j++, k++) {
                sceVu0CopyVector((float *) buf, stP[indexP[k]]);
                buf += 4;
                data_len++;
            }
        }

        i += size;

        if (i < vert_num) {
            size = vert_num - i;

            if (size > 48) {
                size = 48;
            }
            j = k = 0;
            if (flag & 2) {
                j = 1;
            }
            if (flag & 1) {
                k = 1;
            }
            size2 = (j + 2 + k) * size + 3 - j;

            *buf++ = VIF_MSCNT;
            *buf++ = 0;
            *buf++ = VIF_STCYCL;

            *buf++ = (size2 << 16) | VIF_UNPACK;
            data_len++;
        }
    } while (i < vert_num);

    *buf++ = VIF_MSCNT;
    *buf++ = 0;
    *buf++ = 0;
    *buf++ = 0;
    data_len++;

    *buf++ = 0xFFFFFFFF;
    *buf++ = 0xFFFFFFFF;
    *buf++ = 0xFFFFFFFF;
    *buf++ = 0xFFFFFFFF;
    data_len++;
    *top = data_len << 4;

    return top;
}

/*
================
ttSetTextureEnv

tw and th are the logarithms of the texture's size.
================
*/
void ttSetTextureEnv(POLYGON_WORK *workP, int tbp, int psm, int cbp, int cpsm, int texw, int texh)
{
    workP->tw = 0;

    do {
        if (texw <= 1 << workP->tw) {
            break;
        }
        workP->tw++;
    } while (workP->tw < 10);

    workP->th = 0;

    do {
        if (texh <= 1 << workP->th) {
            break;
        }
        workP->th++;
    } while (workP->th < 10);

    workP->tbp = tbp;
    workP->tbw = texw / 64;
    workP->psm = psm;
    workP->cbp = cbp;
    workP->cpsm = cpsm;
}

/*
================
ttSetRGBA
================
*/
void ttSetRGBA(sceVu0IVECTOR *rgba, int r, int g, int b, int a)
{
    (*rgba)[0] = r;
    (*rgba)[1] = g;
    (*rgba)[2] = b;
    (*rgba)[3] = a;
}

/*
================
ttSetRGBA4
================
*/
void ttSetRGBA4(POLYGON_WORK *workP, int r, int g, int b, int a)
{
    int i;
    sceVu0IVECTOR *rgba;

    rgba = &workP->rgba0;
    for (i = 0; i < 4; i++) {
        (*rgba)[0] = r;
        (*rgba)[1] = g;
        (*rgba)[2] = b;
        (*rgba)[3] = a;
        rgba++;
    }
}

/*
================
ttSetRGBA3
================
*/
void ttSetRGBA3(POLYGON_WORK *workP, int r, int g, int b, int a)
{
    int i;
    sceVu0IVECTOR *rgba;

    rgba = &workP->rgba0;
    for (i = 0; i < 3; i++) {
        (*rgba)[0] = r;
        (*rgba)[1] = g;
        (*rgba)[2] = b;
        (*rgba)[3] = a;
        rgba++;
    }
}

/*
================
ttSetRGBA2
================
*/
void ttSetRGBA2(POLYGON_WORK *workP, int r, int g, int b, int a)
{
    int i;
    sceVu0IVECTOR *rgba;

    rgba = &workP->rgba0;
    for (i = 0; i < 2; i++) {
        (*rgba)[0] = r;
        (*rgba)[1] = g;
        (*rgba)[2] = b;
        (*rgba)[3] = a;
        rgba++;
    }
}

/*
================
ttSetXYZ
================
*/
void ttSetXYZ(sceVu0IVECTOR *xyz, int x, int y, int z)
{
    (*xyz)[0] = x;
    (*xyz)[1] = y;
    (*xyz)[2] = z;
}

/*
================
ttSetXYZ4
================
*/
void ttSetXYZ4(POLYGON_WORK *workP, int x1, int y1, int z1, int x2, int y2, int z2, int x3, int y3, int z3, int x4,
        int y4, int z4)
{
    workP->xyz0[0] = x1;
    workP->xyz0[1] = y1;
    workP->xyz0[2] = z1;
    workP->xyz1[0] = x2;
    workP->xyz1[1] = y2;
    workP->xyz1[2] = z2;
    workP->xyz2[0] = x3;
    workP->xyz2[1] = y3;
    workP->xyz2[2] = z3;
    workP->xyz3[0] = x4;
    workP->xyz3[1] = y4;
    workP->xyz3[2] = z4;
}

/*
================
ttSetUV4
================
*/
void ttSetUV4(POLYGON_WORK *workP, int u1, int v1, int u2, int v2, int u3, int v3, int u4, int v4)
{
    int i;    // unused in the original as well

    workP->u0 = u1;
    workP->v0 = v1;
    workP->u1 = u2;
    workP->v1 = v2;
    workP->u2 = u3;
    workP->v2 = v3;
    workP->u3 = u4;
    workP->v3 = v4;
}

/*
================
ttSetPrim

Sets the bits of bitmask in the primitive's register to flag.
================
*/
void ttSetPrim(POLYGON_WORK *workP, int flag, int bit, int bitmask)
{
    workP->prim &= ~bitmask;
    workP->prim |= flag << bit;
}

/*
================
ttSetPolyT4
================
*/
void ttSetPolyT4(POLYGON_WORK *workP, int flag)
{
    workP->gifTagPrim = gifTagPrim;
    workP->gifTagReg = gifTagFT4;
    workP->prim = ((long) flag << 3) | 0x114;
    workP->nvert = 4;
    workP->flag = 1;
}

/*
================
ttSetPoly4
================
*/
void ttSetPoly4(POLYGON_WORK *workP, int flag)
{
    workP->gifTagPrim = gifTagPrim;
    workP->gifTagReg = gifTagF4;
    workP->prim = ((long) flag << 3) | 4;
    workP->nvert = 4;
    workP->flag = 0;
}

/*
================
ttSetPolyT3
================
*/
void ttSetPolyT3(POLYGON_WORK *workP, int flag)
{
    workP->gifTagPrim = gifTagPrim;
    workP->gifTagReg = gifTagFT3;
    workP->prim = ((long) flag << 3) | 0x113;
    workP->nvert = 3;
    workP->flag = 1;
}

/*
================
ttSetPoly3
================
*/
void ttSetPoly3(POLYGON_WORK *workP, int flag)
{
    workP->gifTagPrim = gifTagPrim;
    workP->gifTagReg = gifTagF3;
    workP->prim = ((long) flag << 3) | 3;
    workP->nvert = 3;
    workP->flag = 0;
}

/*
================
ttSetLineT
================
*/
void ttSetLineT(POLYGON_WORK *workP, int flag)
{
    workP->gifTagPrim = gifTagPrim;
    workP->gifTagReg = gifTagLineT;
    workP->prim = ((long) flag << 3) | 0x111;
    workP->nvert = 2;
    workP->flag = 1;
}

/*
================
ttSetLine
================
*/
void ttSetLine(POLYGON_WORK *workP, int flag)
{
    workP->gifTagPrim = gifTagPrim;
    workP->gifTagReg = gifTagLine;
    workP->prim = ((long) flag << 3) | 1;
    workP->nvert = 2;
    workP->flag = 0;
}

/*
================
ttDrawPrim

Builds the packet in the scratchpad and sends it at once.
================
*/
void ttDrawPrim(POLYGON_WORK *workP, sceDmaChan *d1)
{
    int r;
    int g;
    int b;
    int a;
    int i;
    int j;
    int *uv;
    int tex_flag;
    sceVu0IVECTOR *vert;
    sceVu0IVECTOR *colorP;
    sceVif1Packet *pkptr;
    sceVif1Packet packet;

    sceVif1PkInit(&packet, (u_long128 *) 0x70000000);
    pkptr = &packet;

    sceVif1PkCnt(pkptr, 0);
    sceVif1PkOpenDirectCode(pkptr, 0);

    sceVif1PkOpenGifTag(pkptr, *(u_long128 *) giftagAD);

    sceVif1PkReserve(pkptr, sceGsSetDefAlphaEnv((sceGsAlphaEnv *) pkptr->pCurrent, 0) * 4);

    sceVif1PkReserve(pkptr, sceGsSetDefTexEnv((sceGsTexEnv *) pkptr->pCurrent, 1, workP->tbp,
            workP->tbw, workP->psm, workP->tw, workP->th, 0, 0, 0, 0, 0) * 4);

    sceVif1PkCloseGifTag(pkptr);

    sceVif1PkOpenGifTag(pkptr, *(u_long128 *) workP->gifTagPrim);

    sceVif1PkAddGsData(pkptr, workP->prim);

    sceVif1PkAddGsData(pkptr, workP->tbp | ((long) workP->tbw << 14) | ((long) workP->psm << 20)
            | ((long) workP->tw << 26) | ((long) workP->th << 30) | 0x400000000L | ((long) workP->cbp << 37)
            | ((long) workP->psm << 51));    // BUG: this is the place of cpsm

    sceVif1PkCloseGifTag(pkptr);

    sceVif1PkOpenGifTag(pkptr, *(u_long128 *) workP->gifTagReg);

    vert = &workP->xyz0;
    colorP = &workP->rgba0;
    uv = &workP->u0;
    tex_flag = workP->flag & 1;

    for (i = 0, j = 0; i < workP->nvert; i++) {
        r = (*colorP)[0];
        g = (*colorP)[1];
        b = (*colorP)[2];
        a = (*colorP)[3];
        sceVif1PkAddGsData(pkptr, r | ((long) g << 8) | ((long) b << 16) | ((long) a << 24) | 0x3F80000000000000L);
        j++;
        if (tex_flag) {
            sceVif1PkAddGsData(pkptr, *uv | ((long) uv[1] << 16));
            j++;
        }
        sceVif1PkAddGsData(pkptr, (*vert)[0] | ((long) (*vert)[1] << 16) | ((long) (*vert)[2] << 32));
        j++;

        vert++;
        colorP++;
        uv += 2;
    }
    if (j & 1) {
        sceVif1PkAddGsData(pkptr, 0);
    }

    sceVif1PkCloseGifTag(pkptr);
    sceVif1PkCloseDirectCode(pkptr);

    sceVif1PkEnd(pkptr, 0);

    sceVif1PkTerminate(pkptr);

    sceDmaSend(d1, (void *) (((int) pkptr->pBase & 0x3FF0) | 0x80000000));
}

/*
================
ttTestTexture

Draws a texture 1:1, to look at it.
================
*/
void ttTestTexture(sceDmaChan *d1, int screenx, int screeny, int tbp, int texw, int texh, int psm, int cbp)
{
    POLYGON_WORK poly;

    ttSetPolyT4(&poly, 0);

    ttSetRGBA4(&poly, 128, 128, 128, 128);

    ttSetTextureEnv(&poly, tbp, psm, 0, 0, texw, texh);

    ttSetUV4(&poly, 0, 0, (texw - 1) << 4, 0, 0, (texh - 1) << 4, (texw - 1) << 4, (texh - 1) << 4);

    ttSetXYZ4(&poly, screenx + 256, screeny + 256, -1, ((texw + 15) << 4) + screenx, screeny + 256, -1, screenx + 256,
            screeny + ((texh + 15) << 4), -1, screenx + ((texw + 15) << 4), screeny + ((texh + 15) << 4), -1);

    ttDrawPrim(&poly, d1);
}

/*
================
ttMoveImage

Copies a part of the drawing hardware's memory within it.
================
*/
void ttMoveImage(sceDmaChan *d1, short sbp, short sbw, short spsm, short x, short y, short w, short h, short tbp)
{
    sceVif1Packet packet;
    sceVif1Packet *pktptr;
    sceGsStoreImage *sp;

    sceVif1PkInit(&packet, (u_long128 *) 0x70000000);
    pktptr = &packet;

    sceVif1PkCnt(pktptr, 0);
    sceVif1PkOpenDirectCode(pktptr, 0);

    sceVif1PkOpenGifTag(pktptr, *(u_long128 *) giftagAD);

    sp = (sceGsStoreImage *) pktptr->pCurrent;

    sceVif1PkReserve(pktptr, sceGsSetDefStoreImage(sp, sbp, sbw, spsm, x, y, w, h) * 4);

    sp->bitbltbuf.DBP = tbp;

    sp->bitbltbuf.DBW = (w >> 6);

    sp->bitbltbuf.DPSM = spsm;

    sp->trxpos.DSAX = 0;

    sp->trxpos.DSAX = 0;    // BUG: DSAY was meant

    sp->trxdir.XDR = 2;

    sceVif1PkCloseGifTag(pktptr);
    sceVif1PkCloseDirectCode(pktptr);

    sceVif1PkEnd(pktptr, 0);

    sceVif1PkTerminate(pktptr);

    sceDmaSend(d1, (void *) (((int) pktptr->pBase & 0x3FF0) | 0x80000000));
}
