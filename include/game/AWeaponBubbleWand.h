#ifndef GAME_AWEAPONBUBBLEWAND_H
#define GAME_AWEAPONBUBBLEWAND_H

#include "game/AWeapon.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ANTCharEntity.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACollisionManager2.h"
#include "game/ABombManager.h"
#include "game/APropBomb.h"
#include "game/AGameplayData.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The Bubbles' wand (0x20 bytes). It keeps the model in AWeapon's m_pUnk04,
// a "nozzle" attachment at 0x10, an effect object at 0x18 and the entity that
// owns the effect at 0x1C. Its TClass registers TObject as the parent, but
// the C++ base and the vtable are AWeapon's.
class AWeaponBubbleWand : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponBubbleWand();

    virtual ~AWeaponBubbleWand();

    // AWeapon's slots 3, 4 and 10; slot 3 is written inline, after the
    // static initialiser, as in the original.
    virtual TINT GetWeaponType() { return 4; }
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void SetVisible(TBOOL a_bUnk);
    virtual void StartBubble(TINT a_iUnk); // slot 13: ABob passes 0

    void ReleaseBubble();
    // Places the wand (ABob passes a matrix) and its effect at the nozzle.
    void SetWandMatrix(const TMatrix44 &a_rcTransform);
    TBOOL IsBlocked(TVector4 &a_rVec);
    // A member the original linker stripped (see the .cpp).
    TFLOAT UnkStripped1() TSTRIPPED;

    TINT m_iNozzleBone;    // 0x10: the "nozzle" bone index returned by FindBone
    TINT m_iEffectState;    // 0x14: the effect's state
    AParticleSystemGeneric *m_pEffect; // 0x18: an effect object
    APropBomb *m_pBomb; // 0x1C: the bomb entity holding the effect
};

#endif
