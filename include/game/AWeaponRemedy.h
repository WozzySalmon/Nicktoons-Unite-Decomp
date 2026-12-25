#ifndef GAME_AWEAPONREMEDY_H
#define GAME_AWEAPONREMEDY_H

#include "game/AWeapon.h"
#include "game/AGroundParticle.h"
#include "toshi/TRef.h"
#include "game/AOscillatingValue.h"
#include "game/AModelInstance.h"

class AAnimatableObject;
class TPString8;
class ANamedAnimation;
class AParticleEmitter;
class AParticleSystemGeneric;

// AWeaponRemedy (0xD0 bytes). Its TClass is registered with TObject as
// the parent, but it inherits AWeapon in C++ (the constructor calls
// __7AWeapon and the vtable has the AWeapon layout).
class AWeaponRemedy : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponRemedy(TPString8 *a_pString);
    virtual ~AWeaponRemedy();

    virtual TINT GetWeaponType() { return 0xD; }
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void SetOwner(ANTWorldEntity *a_pEntity);
    virtual TBOOL IsUnlocked() { return TFALSE; }

    void OnOpened();
    void EndRemedy();
    void CancelRemedy();
    void SetLocatorBone(TINT a_iLocatorBone);
    void ResetLocatorBone();
    void UpdateGlowBillboard();
    void SetRemedyActive(TINT a_iActive);
    void StartHealBeam();
    void SetRemedyVisible(TINT a_iVisible);
    void CreateAnimations();

    AGroundParticle m_oGroundParticle;           // 0x10
    AParticleSystemGeneric *m_pEffect1;       // 0x80
    AParticleSystemGeneric *m_pEffect2;       // 0x84
    AParticleEmitter *m_pEmitter;       // 0x88
    TRef<AModelInstance> m_pGlowModel;   // 0x8C
    AOscillatingValue m_oGlowScale;           // 0x90
    AAnimatableObject *m_pAnimatable;     // 0xA8
    ANamedAnimation *m_pAnimation;          // 0xAC
    ANamedAnimation *m_pLoopAnimation;          // 0xB0
    ANamedAnimation *m_pIdleAnimation;          // 0xB4
    TINT m_iRemedyState;                   // 0xB8
    TINT m_iLocatorBone;                   // 0xBC
    TINT m_iActive;                   // 0xC0
    TFLOAT m_fHealTime;                 // 0xC4
    TFLOAT m_fEffectDelay;                 // 0xC8
    TFLOAT m_fStartTime;                 // 0xCC
};

#endif
