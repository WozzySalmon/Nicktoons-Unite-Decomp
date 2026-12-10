#ifndef GAME_TUNK7F02FA7C_H
#define GAME_TUNK7F02FA7C_H

#include "toshi/Defines.h"
#include "game/TUnk800B7048.h"
#include "toshi/TInputGCDeviceController.h"

// The singleton at lbl_801956BC: the controller button glyphs. It owns an
// array of four 0x18-byte entries allocated with TMalloc.

// One pad's rumble: a list of steps (a time and a motor command each) played
// in turn on the pad's motor (0x18 bytes, code in game/TUnk7F2ABEBCEntry.cpp).
class TUnk7F2ABEBCEntry {
public:
    TUnk7F2ABEBCEntry();
    // Stops the motor and lets go of the pad.
    void Unk7F2ABF2C();
    // Gives the entry its pad and turns it on; returns TTRUE.
    TBOOL Unk7F2ABF10(TInputGCDeviceController *a_pController);
    // Turns it on (and off, which stops the motor).
    void Unk7F2ABFA4(TINT a_iEnable);
    // Plays the steps that are due.
    void Unk7F2ABFF0(TFLOAT a_fDeltaTime);
    // Pauses it (stopping the motor) or goes on.
    void Unk7F2AC0E0(TINT a_iPause);
    void Unk7F2ABF64();
    // Starts a_iNumSteps steps if it has a pad and has finished the last ones.
    TBOOL Unk7F2AC144(TInputGCDeviceController::MotorCommand *a_pSteps, TINT a_iNumSteps);

    ~TUnk7F2ABEBCEntry();

    TUINT32 m_uiFlags;                        // 0x0: 1 on, 2 paused
    TInputGCDeviceController *m_pController;  // 0x4
    TInputGCDeviceController::MotorCommand *m_pSteps; // 0x8
    TINT m_iNumSteps;                         // 0xC
    TINT m_iStep;                             // 0x10
    TFLOAT m_fTime;                           // 0x14
};

class TUnk7F02FA7C {
public:
    TUnk7F02FA7C();
    ~TUnk7F02FA7C();

    TBOOL Unk7F02FAC8();
    void Unk7F02FB6C(TFLOAT a_fValue);
    void Unk7F02FBFC();
    void Unk7F02FC78(TINT a_iValue);
    void Unk7F02FCFC(TINT a_iValue);
    TUnk7F2ABEBCEntry *Unk7F02FDA0();
    TBOOL Unk7F02FE44(TUINT a_iIndex, const TUnk800B7048Float **a_ppSounds, TINT *a_pCount);

    static TUnk7F02FA7C *ms_pSingleton; // lbl_801956BC, this unit's .sdata

    TUnk7F2ABEBCEntry *m_pEntries; // 0x00: four entries (new[] cookie before them)
    TINT m_iCount;               // 0x04
    TINT m_iFlags;               // 0x08
};

#endif
