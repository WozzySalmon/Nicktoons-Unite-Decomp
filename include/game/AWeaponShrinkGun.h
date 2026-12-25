#ifndef GAME_AWEAPONSHRINKGUN_H
#define GAME_AWEAPONSHRINKGUN_H

#include "game/AWeapon.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/AShadowManager.h"
#include "game/AModelManager.h"

// The shrink gun (0x300 bytes): five aiming effects at 0x10, each 0x90
// bytes, then a nozzle bone, the current target index and five target
// pointers. The virtual overrides are the slots of AWeapon.
class AWeaponShrinkGun : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponShrinkGun();
    virtual ~AWeaponShrinkGun(); // fn_7F19A8D4

    virtual TINT GetWeaponType();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Fire(const TVector4 &a_rVec, TBOOL a_bUnk);
    void GetMaxTargets();
    void GetAimDirection(TVector4 &a_rVec);
    void StopRays();
    // TTRUE while the first aiming effect is active (AJimmy's slot 25).
    // TSTRIPPED: this unit writes every inline member; the original has no
    // copy of this one.
    TBOOL IsAiming() const TSTRIPPED;

    AShrinkAimEffect m_aRays[5];       // 0x10..0x2E0
    TINT m_iNozzleBone;                 // 0x2E0: the nozzle bone index
    TINT m_iCurrentTarget;                 // 0x2E4: current target, -1 when none
    ANTWorldEntity *m_aTargets[5]; // 0x2E8..0x2FC
    TUINT8 m_aUnk2FC[4];           // 0x2FC
}; // 0x300

inline TBOOL AWeaponShrinkGun::IsAiming() const { return m_aRays[0].IsAiming(); }

// Defined inline: the original emits this copy after the static initialiser.
inline TINT AWeaponShrinkGun::GetWeaponType() { return 9; }

// g_pModelManager is a pointer to the model manager at AApplication+0x40.
extern AModelManager *g_pModelManager __asm__("g_pModelManager");

#endif
