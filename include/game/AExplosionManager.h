#ifndef GAME_AEXPLOSIONMANAGER_H
#define GAME_AEXPLOSIONMANAGER_H

#include "game/AExplosionEffect.h"
#include "game/AWorldStateView.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TSingleton.h"

class TPString8;

// A TSingleton (pointer at g_pExplosionManager) with eight rats. Its unit is still the
// original's code, so its effect-creating function keeps its address's name.
// Both APropCrockerValve and AProjectilePopperMine call it.
class AExplosionManager : public TSingleton<AExplosionManager> {
public:
    AExplosionManager();
    virtual ~AExplosionManager();
    // Starts an effect and returns it (APlayerEntity uses the result).
    AExplosionEffect *StartExplosion(const TVector4 &a_rUnk1, const TPString8 &a_rUnk2,
                     const TPString8 &a_rUnk3, const TString8 &a_rUnk4,
                     const TString8 &a_rUnk5, TINT a_iUnk6,
                     const TVector4 &a_rUnk7, TINT a_iUnk8,
                     TFLOAT a_fUnk9);
    void Update(TFLOAT a_fDeltaTime);
    void UpdateBillboards();
    void StopAll();

    // 0x0: the empty TSingleton base still takes 4 bytes
    TUINT8 m_aUnk04[0xC]; // 0x4
    AExplosionEffect m_aRat[8]; // 0x10..0x60F: the eight rats in this unit

};

#endif
