#ifndef GAME_ASPAWNRINGEFFECT_H
#define GAME_ASPAWNRINGEFFECT_H

#include "toshi/Defines.h"
#include "toshi/TNodeList.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"

class AParticleSystemGeneric;
class ANTWorldEntity;

// The spawn ring effect (0x98 bytes, code in game/ASpawnRingEffect.cpp): five
// "fx_spawnring" rings that rise from an entity's feet and fade, two more
// that grow, a light ("fx_pickupvolumelightpower") and up to five
// "enemy_spawn" particle effects. ASpawnRingManager keeps ten of them.
class ASpawnRingEffect : public TNodeList<ASpawnRingEffect>::TNode {
public:
    ASpawnRingEffect();
    ~ASpawnRingEffect();

    // Starts the effect at a_pTarget's feet. a_iType 1 adds two particle
    // effects, 2 adds five.
    void Start(ANTWorldEntity *a_pTarget, TINT a_iType);
    void Update(TFLOAT a_fDeltaTime);
    // Stops the effect; a_bRelease also gives the models back.
    void Stop(TINT a_bRelease);
    // Moves ring a_iRing (0 to 4) up and fades it.
    void RaiseRing(TFLOAT a_fDeltaTime, TINT a_iRing);
    // Grows ring a_iRing (5 or 6) and fades it.
    void GrowRing(TFLOAT a_fDeltaTime, TINT a_iRing);

    ANTWorldEntity *m_pTarget;             // 0xC
    TINT m_iUnk10;                         // 0x10: 0 while the slot is free
    TRef<AModelInstance> m_aModels[8];     // 0x14: seven rings, then the light
    TFLOAT m_afLife[8];                    // 0x34: each ring's time left
    TFLOAT m_afSpeed[8];                   // 0x54: rings 0 to 4's upward speed
    TFLOAT m_afScale[2];                   // 0x74: rings 5 and 6's size
    AParticleSystemGeneric *m_apEffects[5]; // 0x7C
    TFLOAT m_fTime;                        // 0x90
    TINT m_iUnk94;                         // 0x94: the type (1 or 2) while the slot is in use
};

#endif
