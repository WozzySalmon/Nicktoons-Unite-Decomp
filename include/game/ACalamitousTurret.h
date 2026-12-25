#ifndef GAME_ACALAMITOUSTURRET_H
#define GAME_ACALAMITOUSTURRET_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/ANamedAnimationSet.h"

class ANamedAnimation;

// A world entity (0x160 bytes) that fires Calamitous' turret projectiles. It
// builds two named animations at 0x150 and 0x154 when constructed with a
// pooled name, and slot 11 counts m_fHitTime down to zero, clearing the model
// instance's vector at 0x50 when it expires. Its main vtable differs from
// ANTWorldEntityAnimated's in slots 1 (the destructor) and 11.
class ACalamitousTurret : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    ACalamitousTurret();
    ACalamitousTurret(const TPString8 &a_rName);
    virtual ~ACalamitousTurret();
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11

    void PlayHitAnimation();
    void PlayDestroyedAnimation();
    void CreateAnimations();

    // Stand-in for the empty string the original keeps in the four zero
    // bytes after "bad_alloc" (an inline function removed by the linker).
    const TCHAR *UnkStripped() TSTRIPPED;
    // Stand-in for a function the original's linker removed. Its -1.0
    // constant stays in .rodata before the vtable.
    TSTRIPPED TFLOAT StrippedNegOne();

    ANamedAnimation *m_pFlinchAnimation; // 0x150
    ANamedAnimation *m_pDestroyedAnimation; // 0x154
    TFLOAT m_fHitTime;        // 0x158
    TINT m_iDestroyed;          // 0x15C
};

inline const TCHAR *ACalamitousTurret::UnkStripped() { return ""; }

#endif
