#ifndef GAME_AINGAMEMAINMENUSTATEVIEW_H
#define GAME_AINGAMEMAINMENUSTATEVIEW_H

#include "toshi/Defines.h"
class AInGameMessageScreenView;

// Placeholder for AInGameMainMenuState (game/AInGameMainMenuState.h, 0xA4 bytes)
// and the object at its 0x5C, which AInGameCharacterScreen::ShowCharacterMessage fills with a message. Only
// the members these units need are declared.
class AInGameMainMenuStateView {
public:
    AInGameMainMenuStateView(TINT a_iUnk) __asm__("__20AInGameMainMenuStatei");
    // The original takes the allocation in r3 and the menu type in r4
    // (AActorTokenMiniGame and ANickToonsWorldState both show this).
    static AInGameMainMenuStateView *Create(void *a_pMem, TINT a_iType) __asm__("__20AInGameMainMenuStatei");
    void SetMenuInputEvent(TINT a_iUnk) __asm__("SetInputEvent__20AInGameMainMenuStatePv");
    TUINT8 m_aUnk00[0x5C];
    AInGameMessageScreenView *m_pMessageScreen; // 0x5C
    TUINT8 m_aUnk60[0xA4 - 0x60]; // the rest of the 0xA4-byte state
};

class AInGameMessageScreenView {
public:
    void ShowMessageWithHint(const TWCHAR *a_pText, const TWCHAR *a_pHint) __asm__("ShowMessageWithHint__17AInGameHintScreenPCUsT1");
    // AInGameCharacterScreen::ShowCharacterMessage (a member function, not a constructor)
    void ShowCharacterMessage(const TWCHAR *a_pText, TINT a_iUnk) __asm__("ShowCharacterMessage__22AInGameCharacterScreenPCUsi");
};

#endif
