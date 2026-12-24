#ifndef GAME_AWEAPONAIRBLASTER_H
#define GAME_AWEAPONAIRBLASTER_H

#include "game/AWeapon.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AParticle.h"
#include "game/AGroundParticle.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// Jimmy's air blaster (0x1A0 bytes). Its TClass is registered with TObject as
// parent, although its C++ base is AWeapon. No Toshi decomp has this class,
// so its own functions keep their addresses' names. The code is in
// src/game/AWeaponAirBlaster.cpp.
class AWeaponAirBlaster : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponAirBlaster();
    virtual ~AWeaponAirBlaster();

    // Slot 4: inline, emitted after the static initialiser in the original.
    virtual TINT GetWeaponType() { return 8; }
    virtual void Update(TFLOAT a_fDeltaTime); // slot 5, fn_7F18CA1C
    virtual void StopCharge();                    // slot 10, fn_7F18C360
    virtual void FireCharged(const TVector4 *a_pVec); // slot 13, fn_7F18C500

    void StartCharge();  // fn_7F18C154, called directly by the player
    void UpdateGlowBillboard();  // fn_7F18CCB4, called directly by the player

    // The four zero bytes just after "bad_alloc" in this unit are the empty
    // string of an inline member the linker removed.
    const TCHAR *UnkStripped() TSTRIPPED;

    TRef<AModelInstance> m_pSphereModel; // 0x10: the three "jimmy_wpnsphere" parts
    TRef<AModelInstance> m_pGlowModel; // 0x14: "jimmy_weaponglow"
    TFLOAT m_fCharge;              // 0x18
    TINT m_iState;                 // 0x1C: 0 idle, 1 charging, 2 charged
    TINT m_iNozzle;                // 0x20
    TFLOAT m_fAngle;               // 0x24
    AParticleSystemGeneric *m_pEffect;    // 0x28
    TFLOAT m_afCharge[3];          // 0x2C
    TUINT8 m_aUnk38[8];            // 0x38
    AGroundParticle m_aEffects[3];    // 0x40, 0xB0, 0x120 (0x70 bytes each)
    TINT m_iSound;                 // 0x190
    TBOOL m_bSound;                // 0x194
    TFLOAT m_fSoundValue;          // 0x198
    TUINT8 m_aUnk19C[4];           // 0x19C..0x19F: alignment to 0x1A0
};

inline const TCHAR *AWeaponAirBlaster::UnkStripped() { return ""; }

#endif
