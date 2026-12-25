#ifndef GAME_AWALKERSHIELD_H
#define GAME_AWALKERSHIELD_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/ALinearPair.h"
#include "game/AShieldFlame.h"
#include "toshi/TRef.h"

// The walker's shield (0x1C0 bytes), a world entity with two models, three
// bone-named sub-objects and an animated value. Its main vtable is
// _vt.13AWalkerShield and its TObject vtable is _vt.13AWalkerShield.7TObject.
class AWalkerShield : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AWalkerShield();
    virtual ~AWalkerShield(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void SetVisible(TINT a_iVisible); // slot 18

    void BuildAnimation();
    void RaiseShield();
    void LowerShield();
    // True while the shield is up (AWalker's death drops it).
    TBOOL IsActive() const TSTRIPPED; // inline below; no copy in the original

    TINT m_iShieldState;                  // 0x150
    ANamedAnimation *m_pAnimation154;   // 0x154
    TFLOAT m_fScaleDuration;                // 0x158
    TRef<AModelInstance> m_oModel15C; // 0x15C
    ALinearPair m_oValue160;        // 0x160
    TFLOAT m_fScaleTime;                // 0x174
    TRef<AModelInstance> m_oModel178; // 0x178
    AShieldFlame m_aObjects17C[3];   // 0x17C..0x19F
    TINT m_aiIndices1A0[3];          // 0x1A0
    TFLOAT m_fRippleTime;                // 0x1AC
    TINT m_iSound1B0;                // 0x1B0
    TUINT8 m_aUnk1B4[0xC];           // 0x1B4..0x1BF
};

inline TBOOL AWalkerShield::IsActive() const { return m_iShieldState != 0; }

#endif
