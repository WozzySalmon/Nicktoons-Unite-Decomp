#ifndef GAME_ACOLOURMARKERS_H
#define GAME_ACOLOURMARKERS_H

// The class has no out-of-line virtual function: game/AColourMarkers.cpp writes
// its vtable and destructor (#pragma implementation), as globals that
// APlayerManager uses.
#pragma interface

#include "toshi/Defines.h"
#include "game/AColourMarkerSlot.h"

class AParticle;
class AParticleEmitter;
class ANTWorldEntity;

// Four coloured particles that follow entities and can be switched on and
// off (code in src/game/AColourMarkers.cpp; the players' copy is at 0x2B0 of
// APlayerManager). The vtable holds only the destructor, which
// is inline: the copy at 0x7F1DFEB0 is the one the vtable needs, and
// APlayerManager's destructor inlines it.
class AColourMarkers {
public:
    AColourMarkers();
    virtual ~AColourMarkers() {}
    void SetParticleCharacter(AParticle *a_pParticle, TINT a_iCharacter);
    void SetFollowed(TINT a_iSlot, ANTWorldEntity *a_pEntity, TINT a_iCharacter);
    void Update();
    void ClearSlot(TINT a_iSlot);
    // Shows (a_iOn 1) or hides every particle when the mode changes.
    void ShowAll(TINT a_iOn);
    // Shows or hides the particle following a_pEntity.
    void ShowFor(ANTWorldEntity *a_pEntity, TINT a_iOn);

    AColourMarkerSlot m_aSlots[4]; // 0x0
    AParticleEmitter *m_pEmitter; // 0x20: the "SetFollowed" emitter, made on first use
    TINT m_iOn;                   // 0x24
};

#endif
