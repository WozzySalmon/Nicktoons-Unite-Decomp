#ifndef GAME_ACALAMITOUSVIEW_H
#define GAME_ACALAMITOUSVIEW_H

#include "game/ANTWorldEntity.h"

// The enemy entity whose ANTCharEntity subobject is at m_pUnk0C+0x10: the
// code in ACalamitousSchedule and ACalamitousBehaviour reaches it with
// ((TUINT8 *)m_pUnk0C - 0x10). The fields below are the ones those units read.
class ACalamitousView : public ANTWorldEntity {
public:
    // This class is a placeholder for ACalamitous (game/ACalamitous.h); these
    // two are ACalamitous's functions, called by their names there.
    TBOOL HasReachedMoveStart() __asm__("HasReachedMoveStart__11ACalamitous");
    // Fires the turret: reads the attack index at 0x41C of r3.
    void PlayTurretDestroyed() __asm__("PlayTurretDestroyed__11ACalamitous");

    TUINT8 m_aUnkD0[0x41C - 0xD0];   // 0xD0..0x41B
    TINT m_iCharacter;                  // 0x41C: the current attack index
    TUINT8 m_aUnk420[0x850 - 0x420]; // 0x420..0x84F
    void *m_pUnk850;                 // 0x850
    TUINT8 m_aUnk854[0x4];           // 0x854..0x857
    TFLOAT m_fBarrierTime;                // 0x858: 0 while the barrier is inactive
};

#endif
