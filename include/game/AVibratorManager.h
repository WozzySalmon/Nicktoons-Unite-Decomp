#ifndef GAME_AVIBRATORMANAGER_H
#define GAME_AVIBRATORMANAGER_H

#include "toshi/Defines.h"
#include "game/AVibrationPattern.h"
#include "toshi/TInputGCDeviceController.h"

// The singleton at AVibratorManager::ms_pSingleton: the controller button glyphs. It owns an
// array of four 0x18-byte entries allocated with TMalloc.

// One pad's rumble: a list of steps (a time and a motor command each) played
// in turn on the pad's motor (0x18 bytes, code in game/TVibrator.cpp).
class TVibrator {
public:
    TVibrator();
    // Stops the motor and lets go of the pad.
    void Destroy();
    // Gives the entry its pad and turns it on; returns TTRUE.
    TBOOL Create(TInputGCDeviceController *a_pController);
    // Turns it on (and off, which stops the motor).
    void Enable(TINT a_iEnable);
    // Plays the steps that are due.
    void Update(TFLOAT a_fDeltaTime);
    // Pauses it (stopping the motor) or goes on.
    void Pause(TINT a_iPause);
    void Reset();
    // Starts a_iNumSteps steps if it has a pad and has finished the last ones.
    TBOOL RunScript(TInputGCDeviceController::MotorCommand *a_pSteps, TINT a_iNumSteps);

    ~TVibrator();

    TUINT32 m_uiFlags;                        // 0x0: 1 on, 2 paused
    TInputGCDeviceController *m_pController;  // 0x4
    TInputGCDeviceController::MotorCommand *m_pSteps; // 0x8
    TINT m_iNumSteps;                         // 0xC
    TINT m_iStep;                             // 0x10
    TFLOAT m_fTime;                           // 0x14
};

class AVibratorManager {
public:
    AVibratorManager();
    ~AVibratorManager();

    TBOOL CreateVibrators();
    void UpdateVibrators(TFLOAT a_fValue);
    void DestroyVibrators();
    void SetPaused(TINT a_iValue);
    void SetEnabled(TINT a_iValue);
    TVibrator *TakeVibrator(TInputGCDeviceController *a_pController);
    TBOOL GetPattern(TUINT a_iIndex, const AVibrationStep **a_ppSounds, TINT *a_pCount);

    static AVibratorManager *ms_pSingleton; // AVibratorManager::ms_pSingleton, this unit's .sdata

    TVibrator *m_pEntries; // 0x00: four entries (new[] cookie before them)
    TINT m_iCount;               // 0x04
    TINT m_iFlags;               // 0x08
};

#endif
