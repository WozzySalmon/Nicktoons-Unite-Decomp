#ifndef GAME_APROJECTILE_H
#define GAME_APROJECTILE_H

#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

// A projectile (0x40 bytes): a T2GenericDList::Node at 0 and a TObject at
// +8, so that its vtable pointer is at +8. None of the Toshi decomps has
// these functions in this layout, so the virtuals keep their slot numbers.
// The code is in src/game/AProjectile.cpp.
class AProjectile : public T2GenericDList::Node, public TObject {
    TDECLARE_CLASS();

public:
    AProjectile(TINT a_iUnk38) __asm__("fn_7F16C494");
    virtual ~AProjectile();

    virtual void Unk03(TFLOAT a_fDeltaTime) __asm__("fn_7F16C550");
    virtual void Unk04() __asm__("fn_7F16C710");
    virtual void Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20) __asm__("fn_7F16C72C");
    virtual void Unk06() __asm__("fn_7F16C630");
    virtual void Unk07() = 0;
    virtual TFLOAT Unk08() __asm__("fn_7F16C714");
    virtual TFLOAT Unk09() __asm__("fn_7F16C720");

    void Unk7F16C5DC(TFLOAT a_fDeltaTime) __asm__("fn_7F16C5DC");
    void Unk7F16C540() __asm__("fn_7F16C540");

    TUINT8 m_aUnk0C[4]; // 0x0C
    TVector4 m_vUnk10;  // 0x10
    TVector4 m_vUnk20;  // 0x20
    TINT m_iUnk30;      // 0x30
    TFLOAT m_fUnk34;    // 0x34: 6.0f from Unk7F16C540
    TINT m_iUnk38;      // 0x38: set by the constructor (AProjectileRemedy passes 1, AProjectileDrip 3)
    TUINT8 m_aUnk3C[4]; // 0x3C
};

// The out-of-line copies emitted with the vtable (the original's linker
// removed the ones no function called).
inline void AProjectile::Unk04() {}
inline TFLOAT AProjectile::Unk08() { return 0.0f; }
inline TFLOAT AProjectile::Unk09() { return 1.0f; }
inline void AProjectile::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();
}

#endif
