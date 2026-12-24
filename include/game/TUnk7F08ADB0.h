#ifndef GAME_TUNK7F08ADB0_H
#define GAME_TUNK7F08ADB0_H

#include "game/TUnk7F0882E4.h"
#include "game/TUnk7F1F6A24.h"
#include "toshi/TPString8.h"

class AModelInstance;

// A 0x70-byte marker (constructor fn_7F08ADB0, vtable lbl_80055FB0): a model
// whose size is the camera distance scale times an animated value (the curve
// at 0x30 runs through `count` evenly spaced keys of 0). The "prop_wspray"
// player component's sibling in game/Unk7F0873E0.cpp creates it.
class TUnk7F08ADB0 : public TUnk7F0882E4 {
public:
    TUnk7F08ADB0(TINT a_iKind, TPString8 a_oName, TINT a_iCount, TFLOAT a_fDuration, TFLOAT a_fUnk60)
        __asm__("fn_7F08ADB0");
    virtual ~TUnk7F08ADB0();

    virtual void Reset();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void UpdateModel();
    virtual void SetUnk18(TINT a_iUnk);

    // fn_7F08AFB0: creates the model.
    void CreateIconModel(TPString8 a_oName) __asm__("fn_7F08AFB0");

    TUnk7F1F6A24 m_oCurve;     // 0x30..0x5F
    TFLOAT m_fUnk60;           // 0x60
    AModelInstance *m_pUnk64;  // 0x64
};

#endif
