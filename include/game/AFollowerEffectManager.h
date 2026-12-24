#ifndef GAME_AFOLLOWEREFFECTMANAGER_H
#define GAME_AFOLLOWEREFFECTMANAGER_H

// Placeholder for the object whose pointer is at g_pFollowerEffectManager (its own unit,
// game/AShieldFlame.cpp, is still the original's code). ABoxGhost registers
// itself with it when bit 4 of its 0xB8 byte is set and takes it out again
// when that bit is cleared. Only the two functions it calls are declared,
// with their addresses' names.
#include "toshi/Defines.h"
#include "game/AEntityFollowParticle.h"

class ANTWorldEntity;
class AParticleEmitter;
class AFollowerEffectManager;

// An empty first base: its constructor stores the object in the singleton
// before anything else and the destructor clears it.
class AFollowerEffectManagerSingleton {
public:
    inline AFollowerEffectManagerSingleton(AFollowerEffectManager *a_pManager);
    inline ~AFollowerEffectManagerSingleton();
};

// The manager of the entity-following effect particles (0x4C bytes, code in
// game/AFollowerEffectManager.cpp): eight followers share one particle effect, which is
// started when the first is used and stopped when the last is gone.
class AFollowerEffectManager : public AFollowerEffectManagerSingleton {
public:
    AFollowerEffectManager();
    virtual ~AFollowerEffectManager();

    // Gives a_pEntity a follower (or finds the one it has) and starts the
    // effect if needed. Returns the follower (really a AEntityFollowParticle), or 0 if
    // all eight are taken.
    // Gives the entity a follower particle (its own if it has one) and
    // returns the follower.
    AEntityFollowParticle *AddFollower(ANTWorldEntity *a_pEntity, TFLOAT a_fValue);
    // Moves every follower's particle to its entity.
    void UpdateFollowers();
    // Takes a_pEntity's follower away and stops the effect when none is left.
    void RemoveFollower(ANTWorldEntity *a_pEntity);
    // The first follower with no entity, or 0.
    AEntityFollowParticle *FindFreeFollower();
    // The follower of a_pEntity, or 0.
    AEntityFollowParticle *FindFollower(ANTWorldEntity *a_pEntity);

    AParticleEmitter *m_pEmitter;      // 0x04: the effect's emitter, 0 when stopped
    AEntityFollowParticle m_aoFollowers[8];     // 0x08

    static AFollowerEffectManager *ms_pSingleton __asm__("g_pFollowerEffectManager");
};

inline AFollowerEffectManagerSingleton::AFollowerEffectManagerSingleton(AFollowerEffectManager *a_pManager)
{
    AFollowerEffectManager::ms_pSingleton = a_pManager;
}

inline AFollowerEffectManagerSingleton::~AFollowerEffectManagerSingleton()
{
    AFollowerEffectManager::ms_pSingleton = TNULL;
}

#endif
