#ifndef DOLPHIN_MTX_H
#define DOLPHIN_MTX_H

#include "dolphin/gx.h"

// Matrix helpers from main.dol used by the effects shader. Declared with
// their addresses until named.
void Unk8001FA6C(TGXMatrix *a_pOut, const TMatrix44 *a_pMatrix) __asm__("fn_8001FA6C");
void Unk8001FB64(TFLOAT *a_pOut, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("fn_8001FB64");

#endif
