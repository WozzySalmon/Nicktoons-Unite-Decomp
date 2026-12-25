#ifndef GAME_APOPPERVACUUM_H
#define GAME_APOPPERVACUUM_H

#include "toshi/Defines.h"
#include "toshi/TRef.h"
#include "game/AParticleBurst.h"
#include "game/ALinearPair.h"

class TVector4;
class AModelInstance;

// The popper's vacuum (0xA0 bytes; at AActorHarvesterSuck+0x170 and the
// jellyfish harvester's 0x4B0): two models ("fx_ppoppervacuum" and its
// additive copy) whose scale is driven by two animated values, plus a
// "dust_ring" burst. The code is game/APopperVacuum.cpp.
class APopperVacuum {
public:
    APopperVacuum();
    ~APopperVacuum();

    // Shows the models at a_pPosition facing a_pDirection and starts the
    // burst at a_rTarget (only when not running yet).
    void Start(TVector4 *a_pPosition, TVector4 *a_pDirection, const TVector4 &a_rTarget);
    // Hides the models.
    void Hide();
    // Grows the models (the values' speeds are positive).
    void Grow();
    // Shrinks the models.
    void Shrink();
    // Advances the values and moves the models (while running).
    void Update(TFLOAT a_fDeltaTime, TVector4 *a_pPosition, TVector4 *a_pDirection, const TVector4 &a_rTarget);
    void UpdateBillboards();
    // TTRUE while running and growing (AJellyFishHarvester's update tests
    // it as a TBOOL). TSTRIPPED: defined after the class.
    TBOOL IsGrowing() const TSTRIPPED;
    // Hides the models if running (AJellyFishHarvester's SetSuckEffect).
    void HideIfRunning() TSTRIPPED;

    TINT m_iRunning;                   // 0x00: 1 while running
    TINT m_iGrowing;                   // 0x04: 1 while growing
    TFLOAT m_fUnk08;                 // 0x08
    TUINT8 m_aUnk0C[0x4];            // 0x0C
    AParticleBurst m_oBurst;           // 0x10..0x63
    TUINT8 m_aUnk64[0xC];            // 0x64
    ALinearPair m_aScales[2];       // 0x70: the two models' scales
    TRef<AModelInstance> m_pModel1;  // 0x98
    TRef<AModelInstance> m_pModel2;  // 0x9C
};

inline TBOOL APopperVacuum::IsGrowing() const { return m_iRunning != 0 && m_iGrowing != 0; }

inline void APopperVacuum::HideIfRunning()
{
    if (m_iRunning != 0)
        Hide();
}

#endif
