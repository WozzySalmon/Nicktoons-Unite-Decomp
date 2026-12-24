#ifndef GAME_ALIVESMANAGER_H
#define GAME_ALIVESMANAGER_H

#include "toshi/Defines.h"
#include "game/TUnkSingletonBase.h"

class ALivesManager : public TUnkSingletonBase<ALivesManager> { // 0xC bytes, vtable at 0x8
public:
    ALivesManager(); // fn_7F1C5420
    virtual ~ALivesManager();

    void AddLives(TINT a_iValue);
    void LoadFromSave();
    // Takes a_iValue off the value (unless ms_bUnk80195D10).
    void RemoveLives(TINT a_iValue);
    void Reset();
    TBOOL IsOut();
    TINT GetLives();
    // Copies the value (not below 0) to the application's 0x6C object.
    void StoreToSave();
    static TBOOL IsSingletonCreated() TSTRIPPED;
    static ALivesManager *ms_pSingleton __asm__("lbl_80195D0C");
    // The first option of the main menu's options screen (AOptionsScreen).
    static void SetInfiniteLives(TBOOL a_bValue);
    static TBOOL ms_bUnk80195D10 __asm__("lbl_80195D10");

    TINT m_iUnk4; // 0x4: the value
};

inline TBOOL ALivesManager::IsSingletonCreated()
{
    return ms_pSingleton != TNULL;
}

#endif
