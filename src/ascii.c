// ascii.c -- writes text with sprites

#include "common.h"

static int asciiCnt;
static int asciiPluCnt;
ttKSPRITE asciiSpr[1024];
FONT *pFont;

/*
================
initFont

sc and ec are the first and last code of the font; px and py the gaps between letters, fx and fy the size of one.
================
*/
int initFont(unsigned int *bp, FONT *font, ttTIM2_INFO *info, FONTMAP *map, unsigned char *cols, int sc, int ec, int px,
        int py, int fx, int fy, int z)
{
    font->info = *info;

    ttMakeTIM2Env(&font->info, &font->env);
    font->env.info.tex01.TFX = font->env.info.tex01e1.TFX = 0;

    font->map = map;
    font->cols = cols;
    font->sc = sc;
    font->ec = ec;
    font->px = px;
    font->py = py;
    font->fx = fx;
    font->fy = fy;
    font->z = z;

    font->usedColor = -1;
    font->col = 0;
}

/*
================
locate
================
*/
void locate(int x, int y)
{
    pFont->x = x;
    pFont->y = y;
}

/*
================
color
================
*/
void color(int col)
{
    pFont->col = col;
}

/*
================
initAscii

Called once for each picture.
================
*/
void initAscii(void)
{
    asciiCnt = 0;
}

/*
================
pstr

Writes s at the place that locate set, and moves it on.
================
*/
void pstr(unsigned char *s)
{
    u_int c;
    int prims = 0;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;

    env = &pFont->env;

    if (asciiCnt >= 1024) {
        return;
    }
    if (pFont->col != pFont->usedColor) {
        int x;    // unused in the original as well
        int y;    // unused in the original as well

        pFont->usedColor = pFont->col;
        prims += setPluralClut(shadeOTP, plural, pFont->info.tex01.CBP, pFont->info.tex01.CBP, pFont->col);
        plural++;
        activePlural[frame & 1]++;
    }

    spr = &asciiSpr[asciiCnt];

    prims += setDefaultEnv(shadeOTP);

    while ((c = *s++) != 0) {
        c -= pFont->sc;

        if (c <= pFont->ec - pFont->sc) {
            FONTMAP *m = &pFont->map[c];

            spr->u0 = m->u << 4;
            spr->v0 = m->v << 4;
            spr->u1 = ((m->u + m->us) << 4);
            spr->v1 = ((m->v + m->vs) << 4);
            spr->xSize = m->xs << 4;
            spr->ySize = m->ys << 4;
            spr->alpha = 128;
            spr->prim = 0;
            prims += ttPutKSprite(shadeOTP, spr, pFont->x, pFont->y, (int) pFont->z, env);

            asciiCnt++;
            spr++;
            if (asciiCnt >= 1024) {
                ttAdd2OTZ(shadeOTZP, (int) pFont->z, prims);
                return;
            }

            pFont->x += (m->xs << 4) + pFont->px;
        }
    }

    ttAdd2OTZ(shadeOTZP, (int) pFont->z, prims);
}

/*
================
calcFontStrlen

The width of s in the font in use, in sixteenths of a pixel.
================
*/
int calcFontStrlen(unsigned char *s)
{
    u_int c;
    int length = 0;

    while ((c = *s++) != 0) {
        c -= pFont->sc;

        if (c <= pFont->ec - pFont->sc) {
            length += (pFont->map[c].xs << 4) + pFont->px;
        }
    }
    return length;
}

/*
================
pstrD

guess: a test. It puts the first letter far outside of the screen.
================
*/
int pstrD(ttOT *otP)
{
    u_int c = 0;
    ttKSPRITE *spr;
    int prims;

    if (asciiCnt >= 1024) {
        return;
    }
    spr = &asciiSpr[asciiCnt];
    {
        FONTMAP *m = &pFont->map[c];

        spr->u0 = m->u << 4;
        spr->v0 = m->v << 4;
        spr->u1 = ((m->u + m->us) << 4);
        spr->v1 = ((m->v + m->vs) << 4);
        spr->xSize = m->xs << 4;
        spr->ySize = m->ys << 4;
        spr->alpha = 128;
        spr->prim = 0;
        prims = ttPutKSprite2(otP, spr, 12800, 12800, 0, NULL, 4);

        asciiCnt++;
        spr++;
    }

    return prims;
}

/*
================
pstrZ

The same as pstr at depth z.
================
*/
void pstrZ(unsigned char *s, int z)
{
    unsigned long save_z;

    save_z = pFont->z;
    pFont->z = z;
    pstr(s);
    pFont->z = save_z;
}

/*
================
useFont

Returns the font that was in use.
================
*/
FONT *useFont(FONT *font)
{
    FONT *qFont;

    if (font != pFont) {
        font->usedColor = -1;
    }

    qFont = pFont;
    pFont = font;

    return qFont;
}
