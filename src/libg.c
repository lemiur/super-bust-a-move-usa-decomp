// libg.c -- matrices from angles, scale and position

#include "common.h"

/*
================
ttRotTransposeMatrix

The matrix of a rotation and a shift, transposed.
================
*/
void ttRotTransposeMatrix(float (*slm)[4], float *rot, float *trs)
{
    float c0;
    float c1;
    float c2;
    float s0;
    float s1;
    float s2;

    c0 = cosf(rot[0]);
    c1 = cosf(rot[1]);
    c2 = cosf(rot[2]);
    s0 = sinf(rot[0]);
    s1 = sinf(rot[1]);
    s2 = sinf(rot[2]);

    slm[0][0] = c1 * c2;
    slm[0][1] = s0 * s1 * c2 - s2 * c0;
    slm[0][2] = s1 * c0 * c2 + s0 * s2;
    slm[0][3] = trs[0];
    slm[1][0] = s2 * c1;
    slm[1][1] = s0 * s1 * s2 + c0 * c2;
    slm[1][2] = s1 * c0 * s2 - s0 * c2;
    slm[1][3] = trs[1];
    slm[2][0] = -s1;
    slm[2][1] = s0 * c1;
    slm[2][2] = c0 * c1;
    slm[2][3] = trs[2];
    slm[3][0] = 0.0f;
    slm[3][1] = 0.0f;
    slm[3][2] = 0.0f;
    slm[3][3] = 1.0f;
}

/*
================
ttScaleMatrix
================
*/
void ttScaleMatrix(float (*m)[4], float *scale)
{
    sceVu0FMATRIX tmp;

    sceVu0UnitMatrix(tmp);

    tmp[0][0] = scale[0];
    tmp[1][1] = scale[1];
    tmp[2][2] = scale[2];

    sceVu0MulMatrix(m, tmp, m);
}

/*
================
ttRotMatrix
================
*/
void ttRotMatrix(float (*slm)[4], float *rot, float *trs)
{
    float c0;
    float c1;
    float c2;
    float s0;
    float s1;
    float s2;

    c0 = cosf(rot[0]);
    c1 = cosf(rot[1]);
    c2 = cosf(rot[2]);
    s0 = sinf(rot[0]);
    s1 = sinf(rot[1]);
    s2 = sinf(rot[2]);

    slm[0][0] = c1 * c2;
    slm[1][0] = s0 * s1 * c2 - s2 * c0;
    slm[2][0] = s1 * c0 * c2 + s0 * s2;
    slm[3][0] = trs[0];
    slm[0][1] = s2 * c1;
    slm[1][1] = s0 * s1 * s2 + c0 * c2;
    slm[2][1] = s1 * c0 * s2 - s0 * c2;
    slm[3][1] = trs[1];
    slm[0][2] = -s1;
    slm[1][2] = s0 * c1;
    slm[2][2] = c0 * c1;
    slm[3][2] = trs[2];
    slm[0][3] = 0.0f;
    slm[1][3] = 0.0f;
    slm[2][3] = 0.0f;
    slm[3][3] = 1.0f;
}
