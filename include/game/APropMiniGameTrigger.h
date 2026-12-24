#ifndef GAME_APROPMINIGAMETRIGGER_H
#define GAME_APROPMINIGAMETRIGGER_H

#include "game/APropTrigger.h"

class AEntityParams;

// An APropTrigger that creates one of the three mini-game states when it is
// triggered. The "MiniGame" property names the state ("rat_catching",
// "rebel_finding" or "sandy_escort"); m_iUnk100 is the state's index, and
// m_iUnk104 stops a second creation. Its own unit is
// src/game/APropMiniGameTrigger.cpp.
class APropMiniGameTrigger : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropMiniGameTrigger(); // fn_7F151ED0, now __20APropMiniGameTrigger
    virtual ~APropMiniGameTrigger(); // fn_7F151F34

    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32, fn_7F151F7C
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 34, fn_7F1520BC
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43, fn_7F152004

    // Compares the property with the three mini-game names in lbl_800B81B4.
    TINT Unk7F152164(const TCHAR *a_szName); // fn_7F152164

    TINT m_iUnk100; // 0x100: 0..2 (or 4 when the name is unknown)
    TINT m_iUnk104; // 0x104: set after the state has been created
    TUINT8 m_aUnk108[8]; // 0x108: to reach the original's 0x110-byte size
};

#endif
