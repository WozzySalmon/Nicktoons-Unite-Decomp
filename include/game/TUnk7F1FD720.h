#ifndef GAME_TUNK7F1FD720_H
#define GAME_TUNK7F1FD720_H

#include "toshi/Defines.h"
#include "toshi/TNodeList.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"

class AParticleSystemGeneric;
class ANTWorldEntity;

// The spawn ring effect (0x98 bytes, code in game/Unk7F1FD720.cpp): five
// "fx_spawnring" rings that rise from an entity's feet and fade, two more
// that grow, a light ("fx_pickupvolumelightpower") and up to five
// "enemy_spawn" particle effects. TUnk7F1FE320 keeps ten of them.
class TUnk7F1FD720 : public TNodeList<TUnk7F1FD720>::TNode {
public:
    TUnk7F1FD720() __asm__("fn_7F1FD720");
    ~TUnk7F1FD720();

    // Starts the effect at a_pTarget's feet. a_iType 1 adds two particle
    // effects, 2 adds five.
    void Unk7F1FD9D0(ANTWorldEntity *a_pTarget, TINT a_iType) __asm__("fn_7F1FD9D0");
    void Unk7F1FDC24(TFLOAT a_fDeltaTime) __asm__("fn_7F1FDC24");
    // Stops the effect; a_bRelease also gives the models back.
    void Unk7F1FDEA4(TINT a_bRelease) __asm__("fn_7F1FDEA4");
    // Moves ring a_iRing (0 to 4) up and fades it.
    void Unk7F1FDF9C(TFLOAT a_fDeltaTime, TINT a_iRing) __asm__("fn_7F1FDF9C");
    // Grows ring a_iRing (5 or 6) and fades it.
    void Unk7F1FE190(TFLOAT a_fDeltaTime, TINT a_iRing) __asm__("fn_7F1FE190");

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
