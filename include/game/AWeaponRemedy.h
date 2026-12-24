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
    virtual void SetOwner(void *a_pEntity);
    virtual TBOOL IsUnlocked() { return TFALSE; }

    void OnOpened();
    void EndRemedy();
    void CancelRemedy();
    void SetLocatorBone(TINT a_iUnk);
    void ResetLocatorBone();
    void UpdateGlowBillboard();
    void SetRemedyActive(TINT a_iUnk);
    void StartHealBeam();
    void SetRemedyVisible(TINT a_iUnk);
    void CreateAnimations();

    AGroundParticle m_oUnk10;           // 0x10
    AParticleSystemGeneric *m_pUnk80;       // 0x80
    AParticleSystemGeneric *m_pUnk84;       // 0x84
    AParticleEmitter *m_pUnk88;       // 0x88
    TRef<AModelInstance> m_pUnk8C;   // 0x8C
    AOscillatingValue m_oUnk90;           // 0x90
    AAnimatableObject *m_pUnkA8;     // 0xA8
    ANamedAnimation *m_pUnkAC;          // 0xAC
    ANamedAnimation *m_pUnkB0;          // 0xB0
    ANamedAnimation *m_pUnkB4;          // 0xB4
    TINT m_iUnkB8;                   // 0xB8
    TINT m_iUnkBC;                   // 0xBC
    TINT m_iUnkC0;                   // 0xC0
    TFLOAT m_fUnkC4;                 // 0xC4
    TFLOAT m_fUnkC8;                 // 0xC8
    TFLOAT m_fUnkCC;                 // 0xCC
};

#endif
