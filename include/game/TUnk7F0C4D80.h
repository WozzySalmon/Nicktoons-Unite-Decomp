#ifndef GAME_TUNK7F0C4D80_H
#define GAME_TUNK7F0C4D80_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TPString8Static.h"

class AEnemy;

// The animations of one knock-back or knock-down: a null-ended list of the
// names the parts are played in (lbl_8005DB68 and the like), how many there
// are, and a flag (rodata 0x8005DAC0..0x8005DBD4, 0xC bytes each).
struct TUnk7F0C4D80Anims {
    TPString8Static **m_ppNames; // 0x0
    TINT m_iCount;               // 0x4
    TINT m_iUnk08;               // 0x8
};

// The ways one kind of knock can go (the sets of lbl_800B8150 and
// lbl_800B815C, which lbl_80195AE4 points to): a set is a list of
// animation lists, and the first of them the enemy's model can play is used.
struct TUnk7F0C4D80Set {
    TUnk7F0C4D80Anims **m_ppAnims; // 0x0
    TINT m_iCount;                 // 0x4
};

// The knock-back and knock-down animations of an enemy (0x30 bytes; the enemy
// keeps it at 0x3F4). a_iUnk20 is the kind (0 to 2), a_iUnk24 the side (0
// back, 1 forward); the parts are played one after the other, each when the
// last has ended (code in game/Unk7F0C4D80.cpp).
class TUnk7F0C4D80 {
public:
    TUnk7F0C4D80(AEnemy *a_pOwner) __asm__("fn_7F0C4D80");
    // Starts the animations a_iKind and a_iSide select, if the enemy is on the ground.
    void Start(TINT a_iKind, TINT a_iSide) __asm__("fn_7F0C4DD4");
    void Stop() __asm__("fn_7F0C4F00");
    // Plays the next part once the last one ended. AEnemy's slot 11 passes
    // its frame time (f1), which is not read.
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0C4F0C");
    TBOOL IsDone() __asm__("fn_7F0C4FDC");
    // Picks the animations for the side, or for the other side (mirrored).
    TBOOL Find(TINT a_iKind, TINT a_iSide, TINT *a_piMirrored) __asm__("fn_7F0C501C");
    TBOOL Select(TINT a_iKind, TINT a_iSide) __asm__("fn_7F0C5090");
    void Play() __asm__("fn_7F0C51DC");
    TINT GetEnded() __asm__("fn_7F0C5250");
    // Tells that the animation a_rName ended.
    void Unk7F0C5258(const TPString8 &a_rName) __asm__("fn_7F0C5258");

    AEnemy *m_pOwner;                       // 0x00
    TUnk7F0C4D80Anims *m_apAnims[2][3];     // 0x04: [side][kind]
    TINT m_iUnk1C;                          // 0x1C: the part being played
    TINT m_iUnk20;                          // 0x20: the kind
    TINT m_iUnk24;                          // 0x24: the side
    TINT m_iUnk28;                          // 0x28: 1 while playing
    TINT m_iUnk2C;                          // 0x2C: 1 when the part ended
};

#endif
