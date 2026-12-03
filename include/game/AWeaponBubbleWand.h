#ifndef GAME_AWEAPONBUBBLEWAND_H
#define GAME_AWEAPONBUBBLEWAND_H

#include "game/AWeapon.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ANTCharEntity.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F1277E8.h"
#include "game/APropBomb.h"
#include "game/TUnk8019599C.h"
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

    virtual ~AWeaponBubbleWand()
    {
        AModelInstance *pModel = m_pUnk04;
        if (pModel) {
            m_pUnk04 = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
        TUnk7F1277E8 *pUnk = TUnk7F1277E8::ms_pSingleton;
        if (pUnk)
            delete pUnk;
    }

    // AWeapon's slots 3, 4 and 10; slot 3 is written inline, after the
    // static initialiser, as in the original.
    virtual TINT Unk7F18BA04() { return 4; }
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime);
    virtual void Unk7F18B490(TBOOL a_bUnk);
    virtual void Unk7F18D078(TINT a_iUnk); // slot 13: ABob passes 0

    void Unk7F18D39C();
    // Places the wand (ABob passes a matrix) and its effect at the nozzle.
    void Unk7F18D47C(const TMatrix44 &a_rcTransform);
    TBOOL Unk7F18D4F8(TVector4 &a_rVec);

    TINT m_iUnk10;    // 0x10: the "nozzle" bone index returned by Unk7F05C16C
    TINT m_iUnk14;    // 0x14: the effect's state
    AParticleSystemGeneric *m_pUnk18; // 0x18: an effect object
    APropBomb *m_pUnk1C; // 0x1C: the bomb entity holding the effect
};

#endif
