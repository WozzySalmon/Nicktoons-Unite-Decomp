#ifndef GAME_TUNK7F1C9FA4_H
#define GAME_TUNK7F1C9FA4_H

#include "toshi/Defines.h"
class TUnk7F1CE928;

// Placeholder for AInGameMainMenuState (game/AInGameMainMenuState.h, 0xA4 bytes)
// and the object at its 0x5C, which AInGameCharacterScreen::ShowCharacterMessage fills with a message. Only
// the members these units need are declared.
class TUnk7F1C9FA4 {
public:
    TUnk7F1C9FA4(TINT a_iUnk) __asm__("__20AInGameMainMenuStatei");
    // The original takes the allocation in r3 and the menu type in r4
    // (AActorTokenMiniGame and ANickToonsWorldState both show this).
    static TUnk7F1C9FA4 *Create(void *a_pMem, TINT a_iType) __asm__("__20AInGameMainMenuStatei");
    void Unk7F1CAAEC(TINT a_iUnk) __asm__("SetInputEvent__20AInGameMainMenuStatePv");
    TUINT8 m_aUnk00[0x5C];
    TUnk7F1CE928 *m_pUnk5C; // 0x5C
    TUINT8 m_aUnk60[0xA4 - 0x60]; // the rest of the 0xA4-byte state
};

class TUnk7F1CE928 {
public:
    void ShowMessageWithHint(const TWCHAR *a_pText, const TWCHAR *a_pHint) __asm__("ShowMessageWithHint__17AInGameHintScreenPCUsT1");
    // AInGameCharacterScreen::ShowCharacterMessage (a member function, not a constructor)
    void ShowCharacterMessage(const TWCHAR *a_pText, TINT a_iUnk) __asm__("ShowCharacterMessage__22AInGameCharacterScreenPCUsi");
};

#endif
