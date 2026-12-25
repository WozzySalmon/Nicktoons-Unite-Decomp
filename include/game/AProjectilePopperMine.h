#ifndef GAME_APROJECTILEPOPPERMINE_H
#define GAME_APROJECTILEPOPPERMINE_H

#include "game/AProjectile.h"
#include "game/AModelInstance.h"
#include "game/AProjectileShadow.h"
#include "toshi/TRef.h"

class ANTWorldEntity;

// A 0x80-byte, 16-aligned projectile named by the unit's
// "AProjectilePopperMine" string: a mine with three models, a countdown and
// a state machine in m_iMineState. The code is in
// src/game/AProjectilePopperMine.cpp. The virtual functions keep the names of
// AProjectile's slots; the new slot and the other functions are named after
// their addresses.
class AProjectilePopperMine : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectilePopperMine();
    virtual ~AProjectilePopperMine();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateBillboards();
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();
    virtual TFLOAT GetShadowHeight();
    virtual void SetMineOwner(ANTWorldEntity *a_pOwner); // slot 11

    void CheckTargetsNear();
    void HitCharactersNearby();
    void StartFalling();

    TFLOAT UnkStripped1() TSTRIPPED;

    TFLOAT m_fSpread;                // 0x40: random spread, in radians
    TFLOAT m_fSpinSpeedX;                // 0x44
    TFLOAT m_fSpinSpeedY;                // 0x48
    TRef<AModelInstance> m_pBody;  // 0x4C: the mine's body
    TRef<AModelInstance> m_pPulse;  // 0x50: the pulse
    TRef<AModelInstance> m_pGlow;  // 0x54: the glow
    TINT m_iDropped;                  // 0x58: 0 or 1, picked by FireFrom
    TINT m_iMineState;                  // 0x5C: the state machine
    TFLOAT m_fMineTime;                // 0x60: the arming/explosion timer
    TFLOAT m_fPulseTime;                // 0x64: the pulse timer
    TFLOAT m_fGlowSize;                // 0x68: the glow size
    AProjectileShadow m_oShadow;          // 0x6C
    ANTWorldEntity *m_pMineOwner;       // 0x7C: the owner, set by slot 11
};

#endif
