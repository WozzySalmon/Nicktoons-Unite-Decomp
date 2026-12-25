#ifndef GAME_ASHOCKWAVEMANAGER_H
#define GAME_ASHOCKWAVEMANAGER_H

#include "toshi/T2Array.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"
#include "game/AShockwave.h"

class ANTCharEntity;
class AParticleEmitter;

// The ground shockwaves (0xA20 bytes, in AShockwaveManager::ms_pSingleton): 16 shots
// (AShockwave, "dust_ring") and the particle emitters of the three kinds
// of shockwave ("shockwave", "shockwave_phase_sholdier" and
// "shockwave_fleabot"), made when first used and dropped when no shot is
// left. The enemy pool of game/AEnemyManager.cpp makes and deletes it. Its
// vtable pointer is last. The code is in src/game/AShockwaveManager.cpp.
class AShockwaveManager : public TSingleton<AShockwaveManager> {
public:
    enum { NUM_SHOTS = 16, NUM_KINDS = 3 };

    AShockwaveManager();
    virtual ~AShockwaveManager();
    // Starts a shockwave of kind a_iKind at a_pPos; the entity is the owner.
    // AShockwaveManager::StartShockwave reads only r4-r7 and f1-f4; r8/r9 at its call sites are
    // leftovers (a constant address and a zero), not arguments.
    void StartShockwave(ANTCharEntity *a_pEntity, TINT a_iUnk, TVector4 *a_pPos, TINT a_iKind,
        TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4);
    // Called once per frame.
    void Update(TFLOAT a_fDeltaTime);
    // The first shot that isn't running (TNULL: none).
    AShockwave *GetFreeShot();

    TUINT8 m_aUnk04[0xC];                     // 0x4
    T2Array<AShockwave, NUM_SHOTS> m_aShots; // 0x10
    AParticleEmitter *m_apEmitters[NUM_KINDS]; // 0xA10
};

#endif
