#ifndef GAME_AENTITYFOLLOWPARTICLE_H
#define GAME_AENTITYFOLLOWPARTICLE_H

#include "toshi/Defines.h"

class ANTWorldEntity;
class AParticle;

// A particle that follows an entity (8 bytes): the entity at 0 and the
// particle at 4, which is moved to the entity's position each time FollowEntity
// is called. The code is in game/AShieldFlame.cpp; the functions keep their
// addresses' names.
class AEntityFollowParticle {
public:
    AEntityFollowParticle();
    // Takes the entity and the particle and moves the particle to the entity.
    void Attach(ANTWorldEntity *a_pEntity, AParticle *a_pParticle);
    // Lets go of both and gives the particle back.
    void Detach();
    void FollowEntity();
    void SetAlpha(TFLOAT a_fAlpha);
    void SetSize(TFLOAT a_fSize);

    TBOOL IsActive() const { return m_pEntity != TNULL; }

    ANTWorldEntity *m_pEntity; // 0x0
    AParticle *m_pParticle;    // 0x4
};

#endif
