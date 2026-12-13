#ifndef GAME_TUNK7F1E5474_H
#define GAME_TUNK7F1E5474_H

#include "toshi/Defines.h"
#include "toshi/TRef.h"
#include "game/TUnk7F1E6E18.h"
#include "game/TUnk7F1F6E64.h"

class TVector4;
class AModelInstance;

// The popper's vacuum (0xA0 bytes; at AActorHarvesterSuck+0x170 and the
// jellyfish harvester's 0x4B0): two models ("fx_ppoppervacuum" and its
// additive copy) whose scale is driven by two animated values, plus a
// "dust_ring" burst. The code is game/Unk7F1E5474.cpp.
class TUnk7F1E5474 {
public:
    TUnk7F1E5474();
    ~TUnk7F1E5474();

    // Shows the models at a_pPosition facing a_pDirection and starts the
    // burst at a_rTarget (only when not running yet).
    void Unk7F1E59D8(TVector4 *a_pPosition, TVector4 *a_pDirection, const TVector4 &a_rTarget);
    // Hides the models.
    void Unk7F1E5AB0();
    // Grows the models (the values' speeds are positive).
    void Unk7F1E5AF8();
    // Shrinks the models.
    void Unk7F1E5B74();
    // Advances the values and moves the models (while running).
    void Unk7F1E5BF8(TFLOAT a_fDeltaTime, TVector4 *a_pPosition, TVector4 *a_pDirection, const TVector4 &a_rTarget);
    void Unk7F1E5CEC();
    // TTRUE while running and growing (AJellyFishHarvester's update tests
    // it as a TBOOL). TSTRIPPED: defined after the class.
    TBOOL IsGrowing() const TSTRIPPED;
    // Hides the models if running (AJellyFishHarvester's fn_7F0E5554).
    void HideIfRunning() TSTRIPPED;

    TINT m_iUnk00;                   // 0x00: 1 while running
    TINT m_iUnk04;                   // 0x04: 1 while growing
    TFLOAT m_fUnk08;                 // 0x08
    TUINT8 m_aUnk0C[0x4];            // 0x0C
    TUnk7F1E6E18 m_oBurst;           // 0x10..0x63
    TUINT8 m_aUnk64[0xC];            // 0x64
    TUnk7F1F6E64 m_aScales[2];       // 0x70: the two models' scales
    TRef<AModelInstance> m_pModel1;  // 0x98
    TRef<AModelInstance> m_pModel2;  // 0x9C
};

inline TBOOL TUnk7F1E5474::IsGrowing() const { return m_iUnk00 != 0 && m_iUnk04 != 0; }

inline void TUnk7F1E5474::HideIfRunning()
{
    if (m_iUnk00 != 0)
        Unk7F1E5AB0();
}

#endif
