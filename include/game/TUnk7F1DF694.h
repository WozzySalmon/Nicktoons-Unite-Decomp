#ifndef GAME_TUNK7F1DF694_H
#define GAME_TUNK7F1DF694_H

// The class has no out-of-line virtual function: game/Unk7F1DF694.cpp writes
// its vtable and destructor (#pragma implementation), as globals that
// TUnk80195D14 uses.
#pragma interface

#include "toshi/Defines.h"
#include "game/TUnk7F1DF694Slot.h"

class AParticle;
class AParticleEmitter;
class ANTWorldEntity;

// Four coloured particles that follow entities and can be switched on and
// off (code in src/game/Unk7F1DF694.cpp; the players' copy is at 0x2B0 of
// TUnk80195D14). The vtable holds only the destructor, which
// is inline: the copy at 0x7F1DFEB0 is the one the vtable needs, and
// TUnk80195D14's destructor inlines it.
class TUnk7F1DF694 {
public:
    TUnk7F1DF694();
    virtual ~TUnk7F1DF694() {}
    void SetParticleCharacter(AParticle *a_pParticle, TINT a_iCharacter);
    void SetFollowed(TINT a_iSlot, ANTWorldEntity *a_pEntity, TINT a_iCharacter);
    void Update() __asm__("fn_7F1DF8B0");
    void ClearSlot(TINT a_iSlot);
    // Shows (a_iOn 1) or hides every particle when the mode changes.
    void ShowAll(TINT a_iOn);
    // Shows or hides the particle following a_pEntity.
    void ShowFor(ANTWorldEntity *a_pEntity, TINT a_iOn);

    TUnk7F1DF694Slot m_aSlots[4]; // 0x0
    AParticleEmitter *m_pEmitter; // 0x20: the "SetFollowed" emitter, made on first use
    TINT m_iOn;                   // 0x24
};

#endif
