#ifndef GAME_TUNK7F1DB3D8_H
#define GAME_TUNK7F1DB3D8_H

#include "toshi/Defines.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F1F6E64.h"
#include "game/TUnk7F1D9410.h"

class ANTWorldEntity;
class ANTCharEntity;

// The 0x90-byte "glow green" block the walker builds at +0x6F0: two models
// that follow a line, a third that marks the end of it and a pulsing particle
// effect. Constructor fn_7F1DB3D8, destructor fn_7F1DB770, the other
// functions are named after their addresses; the walker still calls the
// originals.
class TUnk7F1DB3D8 {
public:
    TUnk7F1DB3D8(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                 TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("fn_7F1DB3D8");
    ~TUnk7F1DB3D8();
    void Fire(const TVector4 &a_rStart, ANTCharEntity *a_pOwner) __asm__("fn_7F1DBA54");
    void Update(const TVector4 &a_rVec, TFLOAT a_fDeltaTime) __asm__("fn_7F1DBDFC");
    // Looks for the characters on the line to a_vTarget (three rays: the
    // middle and two to its sides) and tells the walker what it hit.
    void CheckCharactersOnLine(TVector4 a_vTarget) __asm__("fn_7F1DC20C");
    // Stretches the line models between the start and a_rTarget.
    void StretchModels(const TVector4 &a_rTarget, TFLOAT a_fDeltaTime) __asm__("fn_7F1DC66C");
    void UpdateBillboards() __asm__("fn_7F1DC84C");
    // TTRUE while the beam is on (AWalker's slot 11 tests it).
    TBOOL IsActive() const { return m_iUnk7C != 0; }

    TRef<AModelInstance> m_aoModels[2];  // 0x0
    TUnk7F1F6E64 m_aoValues[2];          // 0x8
    ANTWorldEntity *m_pOwner;            // 0x30
    TUINT8 m_aUnk34[0xC];                // 0x34..0x3F
    TVector4 m_vUnk40;                   // 0x40
    TUnk7F1DB0E0 m_oEffect;              // 0x50
    TINT m_iUnk7C;                       // 0x7C
    TFLOAT m_fUnk80;                     // 0x80
    TINT m_iUnk84;                       // 0x84
    TFLOAT m_fUnk88;                     // 0x88
    TRef<AModelInstance> m_oEnd;         // 0x8C
};

#endif
