#ifndef GAME_ASTATICMOTOR_H
#define GAME_ASTATICMOTOR_H

#include "game/AMotorComponent.h"

// A motor that doesn't move (0x30 bytes): every function gives a zero or
// does nothing, except a vector at 0x20 (VEC_POSZ at first) that can be set
// and read. Its functions are all inline, emitted after the static
// initialiser in the order below (not the vtable's), and keep their
// addresses' names, so they are defined after the class. The code is in
// src/game/AStaticMotor.cpp.
class AStaticMotor : public AMotorComponent {
    TDECLARE_CLASS();

public:
    AStaticMotor();
    virtual ~AStaticMotor();

    virtual TFLOAT Unk11() __asm__("fn_7F0BC810");
    virtual TFLOAT Unk12() __asm__("fn_7F0BC81C");
    virtual void Unk13() __asm__("fn_7F0BC828");
    virtual TINT Unk14() __asm__("fn_7F0BC82C");
    virtual TINT Unk15() __asm__("fn_7F0BC834");
    virtual TINT Unk16() __asm__("fn_7F0BC83C");
    virtual void Unk17(TVector4 &a_rOut) __asm__("fn_7F0BC844");
    virtual void Unk18() __asm__("fn_7F0BC870");
    virtual void Unk19() __asm__("fn_7F0BC874");
    virtual void Unk20() __asm__("fn_7F0BC878");
    virtual TFLOAT Unk21() __asm__("fn_7F0BC87C");
    virtual TFLOAT Unk22() __asm__("fn_7F0BC888");
    virtual const TVector4 &Unk23() __asm__("fn_7F0BC894");
    virtual TVector4 &Unk24() __asm__("fn_7F0BC8A0");
    virtual void Unk25(const TVector4 &a_rVec) __asm__("fn_7F0BC8A8");
    virtual void Unk26() __asm__("fn_7F0BC8D0");
    virtual TINT Unk27() __asm__("fn_7F0BC8D4");
    virtual void Unk7F0BB14C() __asm__("fn_7F0BC8DC");
    virtual void Unk7F0BB150() __asm__("fn_7F0BC8E0");
    virtual void Unk47() __asm__("fn_7F0BC8E4");
    virtual TFLOAT Unk31() __asm__("fn_7F0BC8E8");
    virtual void Unk7F0BB164() __asm__("fn_7F0BC8F4");
    virtual const TVector4 &Unk7F0BB168() __asm__("fn_7F0BC8F8");
    virtual TINT Unk36() __asm__("fn_7F0BC904");
    virtual void Unk37() __asm__("fn_7F0BC90C");
    virtual void Unk42() __asm__("fn_7F0BC910");
    virtual void Unk43() __asm__("fn_7F0BC914");
    virtual TINT Unk38() __asm__("fn_7F0BC918");
    virtual void Unk39() __asm__("fn_7F0BC920");
    virtual TINT Unk40() __asm__("fn_7F0BC924");
    virtual void Unk41() __asm__("fn_7F0BC92C");
    virtual TVector4 Unk46() __asm__("fn_7F0BC930");

    TUINT8 m_aUnk18[0x8]; // 0x18
    TVector4 m_vUnk20;    // 0x20
};

inline TFLOAT AStaticMotor::Unk11() { return 0.0f; }
inline TFLOAT AStaticMotor::Unk12() { return 0.0f; }
inline void AStaticMotor::Unk13() {}
inline TINT AStaticMotor::Unk14() { return 0; }
inline TINT AStaticMotor::Unk15() { return 0; }
inline TINT AStaticMotor::Unk16() { return 0; }
inline void AStaticMotor::Unk17(TVector4 &a_rOut) { a_rOut = TVector4::VEC_ZERO; }
inline void AStaticMotor::Unk18() {}
inline void AStaticMotor::Unk19() {}
inline void AStaticMotor::Unk20() {}
inline TFLOAT AStaticMotor::Unk21() { return 0.0f; }
inline TFLOAT AStaticMotor::Unk22() { return 0.0f; }
inline const TVector4 &AStaticMotor::Unk23() { return TVector4::VEC_ZERO; }
inline TVector4 &AStaticMotor::Unk24() { return m_vUnk20; }
inline void AStaticMotor::Unk25(const TVector4 &a_rVec) { m_vUnk20 = a_rVec; }
inline void AStaticMotor::Unk26() {}
inline TINT AStaticMotor::Unk27() { return 0; }
inline void AStaticMotor::Unk7F0BB14C() {}
inline void AStaticMotor::Unk7F0BB150() {}
inline void AStaticMotor::Unk47() {}
inline TFLOAT AStaticMotor::Unk31() { return 0.0f; }
inline void AStaticMotor::Unk7F0BB164() {}
inline const TVector4 &AStaticMotor::Unk7F0BB168() { return TVector4::VEC_ZERO; }
inline TINT AStaticMotor::Unk36() { return 1; }
inline void AStaticMotor::Unk37() {}
inline void AStaticMotor::Unk42() {}
inline void AStaticMotor::Unk43() {}
inline TINT AStaticMotor::Unk38() { return 0; }
inline void AStaticMotor::Unk39() {}
inline TINT AStaticMotor::Unk40() { return 0; }
inline void AStaticMotor::Unk41() {}
// Returned through a reference: `return TVector4::VEC_NEGY` loads the first
// word before taking the vector's address.
inline TVector4 AStaticMotor::Unk46()
{
    const TVector4 &rVec = TVector4::VEC_NEGY;
    return rVec;
}

#endif
