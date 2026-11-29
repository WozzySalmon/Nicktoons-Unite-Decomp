#ifndef GAME_AWEAPONQUARTERBACKGEAR_H
#define GAME_AWEAPONQUARTERBACKGEAR_H

#include "game/AWeapon.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

class APlayerEntity;
class AJimmy;

// Jimmy's quarterback gear (0x4C bytes), in game/AWeaponQuarterBackGear.cpp.
// The two counted models are the helmet and pads; the two words at 0x34 and
// 0x38 are the spine and head bones of the entity's model. The remaining
// fields keep their offsets because this unit gives them no names.
class AWeaponQuarterBackGear : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponQuarterBackGear();
    virtual ~AWeaponQuarterBackGear();

    TINT Unk7F18BA04() { return 0xB; }
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime);
    virtual void Unk7F18BA14(void *a_pEntity);
    virtual void Unk7F18BA1C();
    virtual void Unk7F18B490(TBOOL a_bUnk);

    void Unk7F198024(const TVector4 &a_rDirection, TBOOL a_bUnk);
    void Unk7F198244();
    void Unk7F198274();
    void Unk7F1982EC();
    void Unk7F19839C();
    void Unk7F198640(TINT a_iUnk);
    void Unk7F1986A4(TINT a_iUnk);
    void Unk7F198708();
    void Unk7F198BD0(TFLOAT a_fDeltaTime);
    TBOOL Unk7F198C40();
    void Unk7F198CB8();

    TFLOAT m_fUnk10;             // 0x10
    TBOOL m_bUnk14;              // 0x14
    TFLOAT m_fUnk18;             // 0x18
    TBOOL m_bUnk1C;              // 0x1C
    TFLOAT m_fUnk20;             // 0x20
    TINT m_iUnk24;               // 0x24
    TFLOAT m_fUnk28;             // 0x28
    TFLOAT m_fUnk2C;             // 0x2C: the entity's speed before the attack
    TRef<AModelInstance> m_pUnk30; // 0x30: counted helmet model
    TINT m_iUnk34;               // 0x34: c_head bone
    TINT m_iUnk38;               // 0x38: c_spine1 bone
    TUINT8 m_aUnk3C[8];          // 0x3C..0x43
    TFLOAT m_fUnk44;             // 0x44
    TFLOAT m_fUnk48;             // 0x48
};

#endif
