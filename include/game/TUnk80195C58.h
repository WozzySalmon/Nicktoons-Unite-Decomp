#ifndef GAME_TUNK80195C58_H
#define GAME_TUNK80195C58_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F1B4744.h"

// Placeholder for the object whose pointer is at lbl_80195C58; its unit is
// still the original's code. APropSeesaw creates two steering nodes with it,
// asks it for the nearest node and joins a node to one it found.
class TUnk80195C58 {
public:
    TUnk7F1B4744 *Unk7F1ADF0C() __asm__("fn_7F1ADF0C");
    void Unk7F1ADF74(TUnk7F1B4744 *a_pNode) __asm__("fn_7F1ADF74");
    TUnk7F1B4744 *Unk7F1AE040(const TVector4 &a_rcVec, TUnk7F1B4744 **a_apNodes, TINT a_iCount, TFLOAT a_fRange) __asm__("fn_7F1AE040");
    void *Unk7F1AE578(TUnk7F1B4744 *a_pNode, void *a_pFound) __asm__("fn_7F1AE578");

    static TUnk80195C58 *ms_pSingleton __asm__("lbl_80195C58");
};

#endif
