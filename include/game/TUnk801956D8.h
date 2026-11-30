#ifndef GAME_TUNK801956D8_H
#define GAME_TUNK801956D8_H

#include "toshi/TInputInterface.h"

// The GUI system (OpenBarnyard's AGUISystem), only as far as its HUD user
// needs: ApplyHUDParams is fn_7F03682C, the singleton is at lbl_801956D8.
class TUnk801956D8 {
public:
    void ApplyHUDParams() __asm__("fn_7F03682C");
    TINT Unk7F0365DC(const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F0365DC");

    static TUnk801956D8 *ms_pSingleton __asm__("lbl_801956D8");

    TUINT8 m_aUnk00[0xD0];
    TUINT32 m_uiUnkD0; // 0xD0: 0xF while the main menu is active
};

#endif
