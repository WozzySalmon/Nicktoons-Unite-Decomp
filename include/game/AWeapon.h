#ifndef GAME_AWEAPON_H
#define GAME_AWEAPON_H

#include "toshi/TObject.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"

class ANTWorldEntity;
class TVector4;

// Base class of the weapons (0x10 bytes), in game/AWeapon.cpp. Neither Toshi
// decomp has this class; the argument types come from the code and the
// subclasses' overrides.
class AWeapon : public TObject {
    TDECLARE_CLASS();

public:
    AWeapon();
    virtual ~AWeapon();

    virtual TINT GetWeaponType(); // returns 0x11
    // Does nothing; the overrides add the time step to a timer.
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Fire(const TVector4 &a_rVec, TBOOL a_bCharged); // does nothing
    virtual void SetOwner(ANTWorldEntity *a_pEntity); // sets m_pEntity
    virtual TBOOL IsVisible();
    virtual TBOOL IsUnlocked();
    virtual void StopCharge(); // does nothing
    virtual void SetVisible(TBOOL a_bVisible);
    virtual TINT GetShotCost(TBOOL a_bUnk1, TBOOL a_bUnk2);

    AModelInstance *GetModel();
    TINT HitEntitiesInFront(const TVector4 &a_rVec, TFLOAT a_fMaxDist, TINT a_iUnk, TFLOAT a_fDotLimit);
    void Rumble(TINT a_ia_i1, TINT a_ia_i2, TINT a_ia_i3);

    TRef<AModelInstance> m_pWeaponModel; // 0x4: a counted model
    ANTWorldEntity *m_pEntity; // 0x8: the entity holding the weapon (AWeapon::GetShotCost checks for an APlayerEntity)
    TINT m_iUnk0C;  // 0xC
};

// The functions in the vtable slots after the destructor are inline in the
// original: GCC writes their copies after the static initialiser.
inline TINT AWeapon::GetWeaponType() { return 0x11; }
inline void AWeapon::Update(TFLOAT a_fDeltaTime) {}
inline void AWeapon::Fire(const TVector4 &a_rVec, TBOOL a_bCharged) {}
inline void AWeapon::SetOwner(ANTWorldEntity *a_pEntity) { m_pEntity = a_pEntity; }
inline void AWeapon::StopCharge() {}

#endif
