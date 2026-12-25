#ifndef GAME_APROJECTILEMANAGER_H
#define GAME_APROJECTILEMANAGER_H

// The projectile manager. AProjectile's Finish hands completed projectiles
// back to it.

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/T2DList.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TSingleton.h"

class AProjectile;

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
    // Takes a projectile of type a_iType from its free list and starts it. The
    // callers cast the result to the class AddProjectiles makes for the type.
    AProjectile *Fire(TINT a_iType, const TVector4 &a_rPos, const TVector4 &a_rDirection);
    void Finish(AProjectile *a_pProjectile);

    T2DList<AProjectile> m_aFree[NUM_TYPES];   // 0x4
    T2DList<AProjectile> m_oActive;            // 0x104
    T2DynamicVector<AProjectile *> m_oFinished; // 0x10C
};

#endif
