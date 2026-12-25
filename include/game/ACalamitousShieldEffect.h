#ifndef GAME_ACALAMITOUSSHIELDEFFECT_H
#define GAME_ACALAMITOUSSHIELDEFFECT_H

#include "game/AShieldEffect.h"

// A small effect of the Calamitous shield. Its vtable is the original's
// _vt.23ACalamitousShieldEffect; its stripped constructor gives the base the pooled name
// "fx_ttshieldimpact" and 1.0f. Its destructor and two overrides are defined
// in src/game/ACalamitousShieldEffect.cpp, after the constructor.
class ACalamitousShieldEffect : public AShieldEffect {
public:
    // The original linker removed the constructor but left its string and
    // constant in .rodata; UnkStripped1 stands for a removed inline function
    // whose "" comes before them.
    TSTRIPPED ACalamitousShieldEffect();
    TSTRIPPED static const TCHAR *UnkStripped1();

    virtual ~ACalamitousShieldEffect(); // slot 0
    virtual void Start(const TVector4 &a_rPosition, TVector4 *a_pHitPosition, void *a_pAttacker); // slot 1
    virtual void Update(TFLOAT a_fDeltaTime); // slot 3
};

inline const TCHAR *ACalamitousShieldEffect::UnkStripped1() { return ""; }

#endif
