#ifndef GAME_APROJECTILEMANAGER_H
#define GAME_APROJECTILEMANAGER_H

// The projectile manager. AProjectile's Unk06 hands completed projectiles
// back to it.

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/T2DList.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TSingleton.h"

class AProjectile;

// The object AProjectileManager::Fire allocates (T2DList<AProjectile>::PopBack) and fills in.
class AProjectileShotView {
public:
    // Attaches the projectile to the thrower's bone (as
    // AProjectileFleabotBossBomb::SetBone).
    void SetBone(TINT a_iBone) { m_iUnk50 = 1; m_iUnk54 = a_iBone; }
    // Sets up a flare: the firing entity, whether the gun was
    // charged and the flare's level (AWeaponFlareGun and AProjectileFlare::SpawnFallingFlares both
    // read every argument before the first store, as an inline call does).
    void SetUp(void *a_pOwner, TINT a_iCharged, void *a_pLevel)
    {
        m_pShooter = a_pOwner;
        m_iCharged = a_iCharged;
        m_pFlareLevel = a_pLevel;
        m_bUnkB4 = TFALSE;
    }

    TUINT8 m_aUnk00[0x8];  // 0x0..0x7
    AProjectile *m_pUnk08; // 0x8: the projectile whose Unk06 the owner calls
    TUINT8 m_aUnk0C[0x14]; // 0xC..0x1F
    TINT m_iUnk20;         // 0x20: the collision query's type filter
    TUINT8 m_aUnk24[0x18]; // 0x24..0x3B
    TINT m_iUnk3C;         // 0x3C: the collision query's owner type
    void *m_pShooter;        // 0x40
    void *m_pBoss;        // 0x44: the boss that fired it
    TUINT8 m_aUnk48[0x8];  // 0x48..0x4F
    TINT m_iUnk50;         // 0x50: 1 when the grunt shock is created
    TINT m_iUnk54;         // 0x54: the grunt bone id
    TUINT8 m_aUnk58[0x4];  // 0x58..0x5B
    TFLOAT m_fDripScale;       // 0x5C: ADripEmitter's random drip scale
    TUINT8 m_aUnk60[0x4];  // 0x60..0x63
    TFLOAT m_fUnk64;       // 0x64: compared with each entity's translation.y
    TUINT8 m_aUnk68[0x1C]; // 0x68..0x83
    TINT m_iCharged;         // 0x84
    TUINT8 m_aUnk88[0x1C]; // 0x88..0xA3
    class ANTWorldEntity *m_pSummoner; // 0xA4: the summoning enemy
    TUINT8 m_aUnkA8[0x8];  // 0xA8..0xAF
    void *m_pFlareLevel;        // 0xB0
    TBOOL m_bUnkB4;        // 0xB4
    TUINT8 m_aUnkB8[0x8];  // 0xB8
    TVector4 m_vOffset;     // 0xC0
    TUINT8 m_aUnkD0[0x14]; // 0xD0..0xE3, AWeaponGhostFist's hit parameters
    TFLOAT m_fUnkE4;       // 0xE4

};

// The projectile manager (0x128 bytes, vtable _vt.18AProjectileManager), in .vmtext
// 0x7F16C7F8-0x7F16D8D4 (src/game/AProjectileManager.cpp). The constructor makes a
// pool of each of the 32 projectile types; Fire moves one from its
// type's free list to the active list, and a projectile that has finished
// goes into m_oFinished (Finish) until the next update puts it back.
class AProjectileManager : public TSingleton<AProjectileManager> {
public:
    enum { NUM_TYPES = 32 };

    AProjectileManager(const TINT *a_piCounts);
    virtual ~AProjectileManager();

    // Adds a_iCount new projectiles of type a_iType to its free list.
    void AddProjectiles(TINT a_iType, TINT a_iCount);
    void Update(TFLOAT a_fDeltaTime);
    void UpdateBillboards();
    AProjectileShotView *Fire(TINT a_iType, const TVector4 &a_rPos, const TVector4 &a_rDirection);
    void Finish(AProjectile *a_pProjectile);

    T2DList<AProjectile> m_aFree[NUM_TYPES];   // 0x4
    T2DList<AProjectile> m_oActive;            // 0x104
    T2DynamicVector<AProjectile *> m_oFinished; // 0x10C
};

#endif
