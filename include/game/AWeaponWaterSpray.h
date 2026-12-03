#ifndef GAME_AWEAPONWATERSPRAY_H
#define GAME_AWEAPONWATERSPRAY_H

#include "game/AWeapon.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TRef.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

// Jimmy's water spray (0x60 bytes). Only the parts the code reads are named;
// the rest is padding. Its TClass is registered with TObject as parent,
// although the C++ base is AWeapon. The virtual functions from AWeapon keep
// their addresses' names; the last slot is this class's own.
class AWeaponWaterSpray : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponWaterSpray() __asm__("fn_7F19C934");
    virtual ~AWeaponWaterSpray();

    // Inline: emitted after the static initialiser in the original.
    virtual TINT Unk7F18BA04();
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime) __asm__("fn_7F19CBA0");
    virtual TBOOL Unk7F18B4BC();
    // Starts firing. Its argument is unused, but the sprinkler passes 0.
    virtual void Unk7F19CAD4(TBOOL a_bUnk) __asm__("fn_7F19CAD4");

    // Takes the model by reference: the original moves it into m_oModel.
    void Unk7F19C988(TRef<AModelInstance> a_refModel, TINT a_iJoint) __asm__("fn_7F19C988");
    void Unk7F19CB40() __asm__("fn_7F19CB40");
    void Unk7F19D1F0(TMatrix44 &a_rMatrix, TVector4 &a_rVector, TINT a_iValue,
                     const TVector4 &a_rDirection) __asm__("fn_7F19D1F0");

    AParticleEmitter *m_pUnk10;          // 0x10
    TRef<AModelInstance> m_pModel;   // 0x14: the spray's model
    TINT m_iState;                   // 0x18
    TFLOAT m_fTime;                  // 0x1C
    TINT m_iNozzle;                  // 0x20: -1 means look up "nozzle"
    TUINT8 m_aUnk24[0xC];            // 0x24
    TQuaternion m_qRotation;         // 0x30
    TVector4 m_vPosition;            // 0x40
    TINT m_iUnk50;                   // 0x50: cycles 0..19
    TUINT8 m_aUnk54[0xC];            // 0x54
};

// Free helpers in this unit.
TINT Unk7F19C7C0(TINT a_iValue) __asm__("fn_7F19C7C0");
TINT Unk7F19C85C(const TCHAR *a_szName) __asm__("fn_7F19C85C");

#endif
