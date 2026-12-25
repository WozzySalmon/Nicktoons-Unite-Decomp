#ifndef GAME_AEXPLOSIONEFFECT_H
#define GAME_AEXPLOSIONEFFECT_H

#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "game/AGroundParticle.h"
#include "game/AParticle.h"
#include "game/ANTWorldEntity.h"
#include "toshi/TPString8.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

// A 0xC0-byte rat of the eight-slot array in TUnk7F1FF8A8. The methods are
// named after their addresses: this class has no TClass and no name in a
// Toshi decompilation.
class AExplosionEffect {
public:
    AExplosionEffect();
    ~AExplosionEffect();
    // Starts the rat (AExplosionManager::StartExplosion passes its arguments on):
    // the two names are kept at 0x1C and 0x20, the model is loaded by
    // a_rModel1's name.
    void Start(const TVector4 &a_rPosition, const TPString8 &a_rName1, const TPString8 &a_rName2,
                     const TString8 &a_rModel1, const TString8 &a_rModel2, TINT a_iUnk,
                     const TVector4 &a_rColour, TFLOAT a_fUnk);
    void Update(TFLOAT a_fDeltaTime);
    void UpdateBillboards();
    TBOOL IsDone() const;
    void Stop();
    void SetFollowed(void *a_pUnk);
    void UpdateFlash();
    void UpdateFireball();
    void UpdateRing();
    void UpdateShadow(TFLOAT a_fDeltaTime);
    void ThrowDebris();

    TVector4 m_vPosition;                  // 0x0
    TRef<AModelInstance> m_aModels[3]; // 0x10..0x1B: the destructor releases them
    const TPString8 *m_pEffectName1;        // 0x1C
    const TPString8 *m_pEffectName2;        // 0x20
    TINT m_iDebrisType;                     // 0x24
    TUINT8 m_aUnk28[0x8];              // 0x28..0x2F
    AGroundParticle m_oShadow;            // 0x30..0x9F
    TFLOAT m_fTime;                   // 0xA0: timer
    AParticle *m_pShadowParticle;               // 0xA4: the shadow's particle
    TFLOAT m_fShadowSpeed;                   // 0xA8
    TFLOAT m_fScale;                   // 0xAC
    ANTWorldEntity *m_pFollowed;          // 0xB0: the entity it follows (the player)
    TUINT8 m_aUnkB4[0xC];              // 0xB4..0xBF
};

#endif
