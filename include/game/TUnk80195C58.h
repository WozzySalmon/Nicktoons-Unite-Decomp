#ifndef GAME_TUNK80195C58_H
#define GAME_TUNK80195C58_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class TUnk7F1AE13C;
#include "game/TUnk7F1B4744.h"
#include "game/AAIWaypoint.h"

class ANTWorldEntity;

// The result of the closest-node search fn_7F1AE13C (at singleton+0x4C).
// fn_7F0A983C reads its size word.
struct TUnk7F1AE13CEntry {
    TINT m_iUnk00;       // 0x00
    TUnk7F1B498C *m_pNode; // 0x04
};

class TUnk7F1AE13CResult {
public:
    TINT Size() const;

    TINT m_iSize;                     // 0x00
    TUnk7F1AE13CEntry m_aNodes[3];    // 0x04
};

// Placeholder for the object whose pointer is at lbl_80195C58; its unit is
// still the original's code. APropSeesaw creates two steering nodes with it,
// asks it for the nearest node and joins a node to one it found.
class TUnk80195C58 {
public:
    TUnk7F1B4744 *Unk7F1ADF0C() __asm__("fn_7F1ADF0C");
    void Unk7F1ADF74(TUnk7F1B4744 *a_pNode) __asm__("fn_7F1ADF74");
    TUnk7F1B4744 *Unk7F1AE040(const TVector4 &a_rcVec, TUnk7F1B4744 **a_apNodes, TINT a_iCount, TFLOAT a_fRange) __asm__("fn_7F1AE040");
    void Unk7F07293C() __asm__("fn_7F07293C");
    TINT Unk7F0729A4() __asm__("fn_7F0729A4");
    TBOOL Unk7F1AEEC0(TUnk7F1B4744 *a_pA, TUnk7F1B4744 *a_pB, void *a_pVector, void *a_pEntity, TINT a_iUnk1, TINT a_iUnk2, TFLOAT *a_pfOut) __asm__("fn_7F1AEEC0");
    void Unk7F1AE1A8(TUnk7F1B4744 *a_pNode, void *a_pSearch, TINT a_iUnk, TINT a_iMax, TFLOAT a_fUnk) __asm__("fn_7F1AE1A8");
    void *Unk7F1AE578(TUnk7F1B4744 *a_pNode, void *a_pFound) __asm__("fn_7F1AE578");
    TUnk7F1AE13CResult *GetClosestNodes(const TVector4 &a_rvPosition, TINT a_iCount, TFLOAT a_fRadius, TUINT a_uiFlags) __asm__("fn_7F1AE13C");
    TINT FindPath(TUnk7F1B498C *a_pStart, TUnk7F1B498C *a_pEnd, ANTWorldEntity *a_pEntity, void *a_pPath, TINT a_iFlags, TINT a_iUnk) __asm__("fn_7F1AEEC0");

    static TUnk80195C58 *ms_pSingleton __asm__("lbl_80195C58");
};

#endif
