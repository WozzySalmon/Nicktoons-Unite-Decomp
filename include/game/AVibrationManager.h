#ifndef GAME_AVIBRATIONMANAGER_H
#define GAME_AVIBRATIONMANAGER_H

#include "game/AVibrationEffect.h"
#include "game/AVibrationPattern.h"
#include "toshi/T2Array.h"
#include "toshi/TSingleton.h"

// A TSingleton (pointer at AVibrationManager::ms_pSingleton). Its vtable is at 0x40C.
class AVibrationManager;

class AVibrationManager : public TSingleton<AVibrationManager> {
public:
    TINT PlayByStrength(TINT a_iUnk, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4);

    AVibrationManager();
    virtual ~AVibrationManager();

    void Update(TFLOAT a_fDeltaTime);
    void Reset();
    void Stop(TINT a_iIndex);
    TINT Play(TINT a_i0, TINT a_iSound, TINT a_i2, TINT a_i3);
    TBOOL CheckHigherPriority(TINT a_i0, TINT a_i1);
    TINT AddRequest(const AVibrationEffect &a_rEntry);
    TINT FindFreeRequest();
    TINT ChooseEffect(TINT a_i0, TINT a_i1);
    TFLOAT GetEffectLength(TINT a_iIndex);
    TBOOL GetEffect(TINT a_iIndex, const AVibrationStep **a_ppSounds, TINT *a_pCount);

    // 0x000: the empty TSingleton base still takes 4 bytes
    T2Array<AVibrationEffect, 32> m_aEntries; // 0x004
    TINT m_i404;                      // 0x404
    TINT m_iDisabled;                   // 0x408: toggled by AFlyThroughState
};

#endif
