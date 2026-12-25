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
    AProjectile(TINT a_iPool);
    virtual ~AProjectile();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateBillboards();
    virtual void FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity);
    virtual void Finish();
    virtual void OnLifeTimeEnd() = 0;
    virtual TFLOAT GetShadowHeight();
    virtual TFLOAT GetShadowScale();

    void UpdateLifeTime(TFLOAT a_fDeltaTime);
    void ResetLifeTime();

    TUINT8 m_aUnk0C[4]; // 0x0C
    TVector4 m_vPosition;  // 0x10
    TVector4 m_vVelocity;  // 0x20
    TINT m_iActive;      // 0x30
    TFLOAT m_fLifeTime;    // 0x34: 6.0f from ResetLifeTime
    TINT m_iPool;      // 0x38: set by the constructor (AProjectileRemedy passes 1, AProjectileDrip 3)
    TUINT8 m_aUnk3C[4]; // 0x3C
};

// The out-of-line copies emitted with the vtable (the original's linker
// removed the ones no function called).
inline void AProjectile::UpdateBillboards() {}
inline TFLOAT AProjectile::GetShadowHeight() { return 0.0f; }
inline TFLOAT AProjectile::GetShadowScale() { return 1.0f; }
inline void AProjectile::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();
}

// The names the level files use (game/APickupKindNames.cpp, game/AMaterialKindNames.cpp).
extern const TCHAR *g_apszPickupKinds[10];
extern const TCHAR *g_apszMaterialKinds[3];

#endif
