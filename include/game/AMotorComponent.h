#ifndef GAME_AMOTORCOMPONENT_H
#define GAME_AMOTORCOMPONENT_H

#include "game/ANavigatingComponent.h"
#include "game/AIMoveGoal.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"

// The base of the components that move an entity (AStaticMotor,
// AGndMotorComponent...): 36 more virtual functions, 26 of them pure, and
// no data of its own (its TClass gives 0x18 bytes). No Toshi decomp has it,
// so the functions keep their numbers in the vtable or their addresses'
// names. The types come from AStaticMotor's and AGndMotorComponent's
// versions (the argument registers that AGndMotorComponent's read; TBOOL
// where a value is 0 or 1). The code is in src/game/AMotorComponent.cpp.
class AMotorComponent : public ANavigatingComponent {
    TDECLARE_CLASS();

public:
    AMotorComponent();
    virtual ~AMotorComponent();

    virtual TFLOAT Unk11() = 0;
    virtual TFLOAT Unk12() = 0;
    virtual void Unk13(TFLOAT a_fUnk) = 0;
    virtual TINT Unk14(TFLOAT a_fUnk, void *a_pUnk) = 0;
    // fn_7F0BAB28 reads no floating-point argument (only the word at 0x80
    // and the two floats at 0x84/0x88), and main's calls pass none: this
    // slot takes no argument.
    virtual TBOOL Unk15() = 0;
    virtual TBOOL Unk16() = 0;
    virtual void Unk17(TVector4 &a_rOut) = 0;
    virtual void Unk18(const TVector4 &a_rVec) = 0;
    virtual void Unk19(TFLOAT a_fUnk) = 0;
    virtual void Unk20(TFLOAT a_fUnk) = 0;
    virtual TFLOAT Unk21() = 0;
    virtual TFLOAT Unk22() = 0;
    virtual const TVector4 &Unk23() = 0;
    virtual TVector4 &Unk24() = 0;
    virtual void Unk25(const TVector4 &a_rVec) = 0;
    virtual void Unk26() = 0;
    // AGndMotorComponent's reads only the second and third arguments.
    virtual TINT Unk27(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType) = 0;
    // Every caller passes its delta time in f1 (ADanny passes 0.0f, AGhostPirate 0.7f).
    virtual void Unk7F0BB14C(const TVector2 &a_rVec, TFLOAT a_fDeltaTime) __asm__("fn_7F0BB14C");
    virtual void Unk7F0BB150(TINT a_iUnk) __asm__("fn_7F0BB150");
    virtual void Unk7F0BB154(const TVector4 &a_rVec, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F0BB154");
    virtual TFLOAT Unk31() = 0;
    virtual TINT Unk7F0BB158() __asm__("fn_7F0BB158");
    virtual void Unk7F0BB160(TINT a_iUnk) __asm__("fn_7F0BB160");
    virtual void Unk7F0BB164(const TVector4 &a_rVec, TFLOAT a_fUnk) __asm__("fn_7F0BB164");
    virtual const TVector4 &Unk7F0BB168() __asm__("fn_7F0BB168");
    virtual TINT Unk36() = 0;
    virtual void Unk37(TINT a_iUnk) = 0;
    virtual TBOOL Unk38() = 0;
    virtual void Unk39(TBOOL a_bUnk) = 0;
    virtual TBOOL Unk40() = 0;
    virtual void Unk41(TBOOL a_bUnk) = 0;
    virtual void Unk42(TFLOAT a_fUnk) = 0;
    virtual void Unk43(TINT a_iUnk) = 0;
    virtual void Unk7F0BB174(TINT a_iUnk) __asm__("fn_7F0BB174");
    virtual TINT Unk7F0BB178() __asm__("fn_7F0BB178");
    virtual TVector4 Unk46() = 0;
};

// Inline, emitted after AMotorComponent.cpp's static initialiser.
inline void AMotorComponent::Unk7F0BB14C(const TVector2 &a_rVec, TFLOAT a_fDeltaTime) {}
inline void AMotorComponent::Unk7F0BB150(TINT a_iUnk) {}
inline void AMotorComponent::Unk7F0BB154(const TVector4 &a_rVec, TFLOAT a_fUnk1, TFLOAT a_fUnk2) {}
inline TINT AMotorComponent::Unk7F0BB158() { return 0; }
inline void AMotorComponent::Unk7F0BB160(TINT a_iUnk) {}
inline void AMotorComponent::Unk7F0BB164(const TVector4 &a_rVec, TFLOAT a_fUnk) {}
inline const TVector4 &AMotorComponent::Unk7F0BB168() { return TVector4::VEC_ZERO; }
inline void AMotorComponent::Unk7F0BB174(TINT a_iUnk) {}
inline TINT AMotorComponent::Unk7F0BB178() { return 0; }

#endif
