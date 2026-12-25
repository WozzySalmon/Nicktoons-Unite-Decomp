#ifndef DOLPHIN_MTX_H
#define DOLPHIN_MTX_H

#include "dolphin/gx.h"

// The part of Nintendo's matrix library the game uses (main.dol's own code).
extern "C" {
void PSMTXIdentity(TGXMatrix *a_pMatrix);
TUINT32 PSMTXInverse(const void *a_pMatrix, TGXMatrix *a_pOut);
void PSMTXTrans(void *a_pMatrix, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ);
void C_MTXOrtho(void *a_pMatrix, TFLOAT a_fTop, TFLOAT a_fBottom, TFLOAT a_fLeft, TFLOAT a_fRight, TFLOAT a_fNear,
                TFLOAT a_fFar);
}

#endif
