#ifndef GAME_APROPMINIGAMETRIGGER_H
#define GAME_APROPMINIGAMETRIGGER_H

#include "game/APropTrigger.h"

class AEntityParams;

// An APropTrigger that creates one of the three mini-game states when it is
// triggered. The "MiniGame" property names the state ("rat_catching",
// "rebel_finding" or "sandy_escort"); m_iMiniGame is the state's index, and
// m_iStarted stops a second creation. Its own unit is
// src/game/APropMiniGameTrigger.cpp.
class APropMiniGameTrigger : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropMiniGameTrigger(); // fn_7F151ED0, now __20APropMiniGameTrigger
    virtual ~APropMiniGameTrigger(); // fn_7F151F34

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32, fn_7F151F7C
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34, fn_7F1520BC
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43, fn_7F152004

    // Compares the property with the three mini-game names in g_apszMiniGameNames.
    TINT GetMiniGameType(const TCHAR *a_szName); // fn_7F152164

    TINT m_iMiniGame; // 0x100: 0..2 (or 4 when the name is unknown)
    TINT m_iStarted; // 0x104: set after the state has been created
    TUINT8 m_aUnk108[8]; // 0x108: to reach the original's 0x110-byte size
};

#endif
