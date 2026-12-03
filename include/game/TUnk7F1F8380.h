#ifndef GAME_TUNK7F1F8380_H
#define GAME_TUNK7F1F8380_H

#include "toshi/Defines.h"

class ANTWorldEntity;
class AParticle;

// A particle that follows an entity (8 bytes): the entity at 0 and the
// particle at 4, which is moved to the entity's position each time Unk7F1F844C
// is called. The code is in game/Unk7F1F8024.cpp; the functions keep their
// addresses' names.
class TUnk7F1F8380 {
public:
    TUnk7F1F8380() __asm__("fn_7F1F8380");
    // Takes the entity and the particle and moves the particle to the entity.
    void Unk7F1F8394(ANTWorldEntity *a_pEntity, AParticle *a_pParticle) __asm__("fn_7F1F8394");
    // Lets go of both and gives the particle back.
    void Unk7F1F8410() __asm__("fn_7F1F8410");
    void Unk7F1F844C() __asm__("fn_7F1F844C");
    void Unk7F1F84D8(TFLOAT a_fAlpha) __asm__("fn_7F1F84D8");
    void Unk7F1F8520(TFLOAT a_fSize) __asm__("fn_7F1F8520");

    TBOOL IsActive() const { return m_pEntity != TNULL; }

    ANTWorldEntity *m_pEntity; // 0x0
    AParticle *m_pParticle;    // 0x4
};

#endif
