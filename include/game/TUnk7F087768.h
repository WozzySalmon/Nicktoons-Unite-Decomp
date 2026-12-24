#ifndef GAME_TUNK7F087768_H
#define GAME_TUNK7F087768_H

#include "game/TUnk7F0882E4.h"
#include "toshi/TPString8.h"

class AAnimatableObject;
class TUnk7F022F6C;

// A 0x40-byte marker (constructor fn_7F087768, vtable lbl_80055800) that
// shows an animated model (looked up by name) at its position. The player
// components create it with their kind and the name of the model
// (game/Unk7F0899C0.cpp: kind 0, "Interaction": kind 5 ...).
class TUnk7F087768 : public TUnk7F0882E4 {
public:
    TUnk7F087768(TINT a_iKind, TPString8 a_oName, TFLOAT a_fUnk30) __asm__("fn_7F087768");
    virtual ~TUnk7F087768();

    virtual void Reset();
    virtual void UpdateModel();
    virtual void SetUnk18(TINT a_iUnk);

    // fn_7F087884: creates the animated model.
    void CreateModel(TPString8 a_oName) __asm__("fn_7F087884");
    // fn_7F087B70: adds a named animation to the model's set.
    void CreateAnimation() __asm__("fn_7F087B70");

    TFLOAT m_fUnk30;              // 0x30: the model's size factor
    AAnimatableObject *m_pUnk34;  // 0x34
    TUnk7F022F6C *m_pUnk38;       // 0x38
};

#endif
