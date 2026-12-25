#ifndef GAME_ALIVESMANAGER_H
#define GAME_ALIVESMANAGER_H

#include "toshi/Defines.h"
#include "game/TStaticSingleton.h"

class ALivesManager : public TStaticSingleton<ALivesManager> { // 0xC bytes, vtable at 0x8
public:
    ALivesManager(); // fn_7F1C5420
    virtual ~ALivesManager();

    void AddLives(TINT a_iValue);
    void LoadFromSave();
    // Takes a_iValue off the value (unless ms_bInfiniteLives).
    void RemoveLives(TINT a_iValue);
    void Reset();
    TBOOL IsOut();
    TINT GetLives();
    // Copies the value (not below 0) to the application's 0x6C object.
    void StoreToSave();
    static TBOOL IsSingletonCreated() TSTRIPPED;
    static ALivesManager *ms_pSingleton __asm__("_13ALivesManager.ms_pSingleton");
    // The first option of the main menu's options screen (AOptionsScreen).
    static void SetInfiniteLives(TBOOL a_bValue);
    static TBOOL ms_bInfiniteLives __asm__("_13ALivesManager.ms_bInfiniteLives");

    TINT m_iLives; // 0x4: the value
};

inline TBOOL ALivesManager::IsSingletonCreated()
{
    return ms_pSingleton != TNULL;
}

#endif
