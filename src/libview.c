// libview.c -- the camera and the projection

#include "common.h"

ttSCREEN ttDefaultScreen =
        { 1024.0f, 1.0f, 0.5f, 2048.0f, 2048.0f, 0.0f, 0.0f, 0.0f, 0.0f, { { 0.0f } }, { { 0.0f } } };
ttVIEW ttDefaultView = {
    { 0.0f, 1.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, -200.0f, 1.0f }, { { 0.0f } }, { { 0.0f } }, { { 0.0f } }
};
sceVu0FMATRIX ttViewScreenMatrix;

/*
================
ttUpdateView

Computes the matrices of screenP and viewP, and the product of both that the drawing uses.
================
*/
void ttUpdateView(ttSCREEN *screenP, ttVIEW *viewP)
{
    sceVu0ViewScreenMatrix(screenP->vs, screenP->scrz, screenP->ax, screenP->ay, screenP->cx, screenP->cy, 0.0f,
            16777215.0f, 64.0f, 65536.0f);

    sceVu0CameraMatrix(viewP->wv, viewP->p, viewP->zd, viewP->yd);
    sceVu0MulMatrix(viewP->ws, screenP->vs, viewP->wv);

    sceVu0MulMatrix(ttViewScreenMatrix, screenP->vs, viewP->wv);
}
