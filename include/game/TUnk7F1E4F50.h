#ifndef GAME_TUNK7F1E4F50_H
#define GAME_TUNK7F1E4F50_H

#pragma interface

#include "toshi/Defines.h"

// A value that moves through up to four keyframes (0x44 bytes; ACrystal has
// two of them, at 0x100 and 0x144). Each keyframe moves the value at its
// rate until it passes the keyframe's target, then the next one starts.
// Its code is game/Unk7F1E4F50.cpp. The vtable pointer at 0x40 is that of
// the class's inline destructor (one slot). The vtable and the out-of-line
// destructor are in that unit, while ACrystalFireCrack inlines the
// destructor: #pragma interface here and #pragma implementation in that unit
// give both.
class TUnk7F1E4F50 {
public:
    struct Key {
        TFLOAT m_fRate;   // 0x0: change per second
        TFLOAT m_fTarget; // 0x4
        TBOOL m_bRising;  // 0x8: the target is not below the one before
    };

    TUnk7F1E4F50(TFLOAT a_fStart);
    virtual ~TUnk7F1E4F50() {}

    // Adds a keyframe.
    void Unk7F1E4F90(TFLOAT a_fRate, TFLOAT a_fTarget);
    // Removes the keyframes and restarts.
    void Unk7F1E5010();
    // Goes back to the start value and the first keyframe.
    void Unk7F1E5038();
    // Advances the value by a_fDelta seconds.
    void Unk7F1E504C(TFLOAT a_fDelta);
    // Always inlined; the out-of-line copy the vtable's unit emits was left
    // out by the original linker.
    TSTRIPPED Key *GetKey(TINT a_iIndex);

    Key m_aKeys[4];  // 0x00
    TINT m_iNumKeys; // 0x30
    TFLOAT m_fStart; // 0x34
    TFLOAT m_fUnk38; // 0x38: the current value
    TINT m_iCurrent; // 0x3C: the current keyframe
};

inline TUnk7F1E4F50::Key *TUnk7F1E4F50::GetKey(TINT a_iIndex)
{
    return &m_aKeys[a_iIndex];
}

#endif
