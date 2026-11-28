#ifndef GAME_AMOTORCOMPONENT_H
#define GAME_AMOTORCOMPONENT_H

#include "game/ANavigatingComponent.h"
#include "toshi/TVector4.h"

// The base of the components that move an entity (AStaticMotor,
// AGndMotorComponent...): 36 more virtual functions, 26 of them pure, and
// no data of its own (its TClass gives 0x18 bytes). No Toshi decomp has it,
// so the functions keep their numbers in the vtable or their addresses'
// names; the pure ones' types come from AStaticMotor's versions. The code
// is in src/game/AMotorComponent.cpp.
class AMotorComponent : public ANavigatingComponent {
    TDECLARE_CLASS();

public:
    AMotorComponent();
    virtual ~AMotorComponent();

    virtual TFLOAT Unk11() = 0;
    virtual TFLOAT Unk12() = 0;
    virtual void Unk13() = 0;
    virtual TINT Unk14() = 0;
    virtual TINT Unk15() = 0;
    virtual TINT Unk16() = 0;
    virtual void Unk17(TVector4 &a_rOut) = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk20() = 0;
    virtual TFLOAT Unk21() = 0;
    virtual TFLOAT Unk22() = 0;
    virtual const TVector4 &Unk23() = 0;
    virtual TVector4 &Unk24() = 0;
    virtual void Unk25(const TVector4 &a_rVec) = 0;
    virtual void Unk26() = 0;
    virtual TINT Unk27() = 0;
    virtual void Unk7F0BB14C() __asm__("fn_7F0BB14C");
    virtual void Unk7F0BB150() __asm__("fn_7F0BB150");
    virtual void Unk7F0BB154() __asm__("fn_7F0BB154");
    virtual TFLOAT Unk31() = 0;
    virtual TINT Unk7F0BB158() __asm__("fn_7F0BB158");
    virtual void Unk7F0BB160() __asm__("fn_7F0BB160");
    virtual void Unk7F0BB164() __asm__("fn_7F0BB164");
    virtual const TVector4 &Unk7F0BB168() __asm__("fn_7F0BB168");
    virtual TINT Unk36() = 0;
    virtual void Unk37() = 0;
    virtual TINT Unk38() = 0;
    virtual void Unk39() = 0;
    virtual TINT Unk40() = 0;
    virtual void Unk41() = 0;
    virtual void Unk42() = 0;
    virtual void Unk43() = 0;
    virtual void Unk7F0BB174() __asm__("fn_7F0BB174");
    virtual TINT Unk7F0BB178() __asm__("fn_7F0BB178");
    virtual TVector4 Unk46() = 0;
};

// Inline, emitted after AMotorComponent.cpp's static initialiser.
inline void AMotorComponent::Unk7F0BB14C() {}
inline void AMotorComponent::Unk7F0BB150() {}
inline void AMotorComponent::Unk7F0BB154() {}
inline TINT AMotorComponent::Unk7F0BB158() { return 0; }
inline void AMotorComponent::Unk7F0BB160() {}
inline void AMotorComponent::Unk7F0BB164() {}
inline const TVector4 &AMotorComponent::Unk7F0BB168() { return TVector4::VEC_ZERO; }
inline void AMotorComponent::Unk7F0BB174() {}
inline TINT AMotorComponent::Unk7F0BB178() { return 0; }

#endif
