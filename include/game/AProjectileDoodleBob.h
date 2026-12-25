#ifndef GAME_APROJECTILEDOODLEBOB_H
#define GAME_APROJECTILEDOODLEBOB_H

#include "game/AProjectile.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntity.h"
#include "game/ADoodleLure.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TBitField.h"
#include "game/AGameplayData.h"

// A 0xC0-byte projectile named by the unit's "AProjectileDoodleBob" string.
// It flies towards DoodleBob, turns towards a pressure switch when it finds
// one, and bounces off the world and the player. The virtual slots after
// AProjectile's ten are from the unit's vtable (_vt.20AProjectileDoodleBob).
class AProjectileDoodleBob : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileDoodleBob();
    virtual ~AProjectileDoodleBob();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual void SetThrower(void *a_pThrower);

    void CreateAnimations();
    void HideModel();
    void AddForwardVelocity(TVector4 &a_rVelocity, const TVector4 &a_rcDirection, TFLOAT a_fUnk1, TFLOAT a_fDeltaTime);
    void AddRandomVelocity(TVector4 &a_rVelocity, TFLOAT a_fUnk1, TFLOAT a_fDeltaTime);
    void AddGravity(TVector4 &a_rVelocity, TFLOAT a_fAcceleration, TFLOAT a_fDeltaTime);
    void SpawnDoodle();
    void AimVelocityAt(TVector4 &a_rVelocity, const TVector4 &a_rcTarget);
    TBOOL FindSwitchBelow(TVector4 &a_rOut, TFLOAT a_fUnk);
    ANTWorldEntity *PickMostInLine(T2DynamicVector<ANTWorldEntity *> *a_pVector);
    void StartUnfold();
    void RequestEnd();
    void ApplyGravity(TFLOAT a_fDeltaTime);

    AAnimatableObject *m_pPlane; // 0x40
    ANamedAnimation *m_pIdleAnimation; // 0x44
    ANamedAnimation *m_pLoopAnimation; // 0x48
    ANamedAnimation *m_pOpenAnimation; // 0x4C
    void *m_pThrower;          // 0x50: the entity that threw it (SetThrower)
    TFLOAT m_fBounceTime;         // 0x54
    TUINT8 m_aUnk58[8];      // 0x58
    TVector4 m_vDirection;       // 0x60
    TVector4 m_vStartPosition;       // 0x70
    TFLOAT m_fTurnAngle;         // 0x80
    TINT m_iUnk84;           // 0x84
    ADoodleLure *m_pLure;  // 0x88
    TUINT8 m_aUnk8C[4];      // 0x8C
    TVector4 m_vLandPosition;       // 0x90
    TVector4 m_vSwitchPosition;       // 0xA0
    TFLOAT m_fTrailTime;         // 0xB0
    TBitField<32> m_oFlightFlags; // 0xB4: bit 0 active, 1, 2, 3, 4, 5, 6
    TINT m_iUnkB8;           // 0xB8
    TUINT8 m_aUnkBC[4];      // 0xBC
};


// GCC emits the class's inline functions after the static initialiser.
inline void AProjectileDoodleBob::SetThrower(void *a_pThrower) { m_pThrower = a_pThrower; }

#endif
