#ifndef GAME_AEXPLOSIONMANAGER_H
#define GAME_AEXPLOSIONMANAGER_H

#include "game/AExplosionEffect.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TSingleton.h"

class TPString8;

// A TSingleton (pointer at g_pExplosionManager) with eight effects. Both
// APropCrockerValve and AProjectilePopperMine call it.
class AExplosionManager : public TSingleton<AExplosionManager> {
public:
    AExplosionManager();
    virtual ~AExplosionManager();
    // Starts an effect and returns it (APlayerEntity uses the result).
    AExplosionEffect *StartExplosion(const TVector4 &a_rPoint, const TPString8 &a_rName1,
                     const TPString8 &a_rName2, const TString8 &a_rModel1,
                     const TString8 &a_rModel2, TINT a_iDebrisType,
                     const TVector4 &a_rColour, TINT a_iUnk8,
                     TFLOAT a_fScale);
    void Update(TFLOAT a_fDeltaTime);
    void UpdateBillboards();
    void StopAll();

    // 0x0: the empty TSingleton base still takes 4 bytes
    // 0x10: the eight effects (0x620 bytes in all: they are 16-byte aligned)
    AExplosionEffect m_aEffects[8] __attribute__((aligned(16)));
};

#endif
