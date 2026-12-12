#ifndef GAME_TUNK801956D8_H
#define GAME_TUNK801956D8_H

#include "toshi/TInputInterface.h"

// The GUI system (OpenBarnyard's AGUISystem), only as far as its HUD user
// needs: ApplyHUDParams is fn_7F03682C, the singleton is at lbl_801956D8.
#include "game/TUnkGUIElement.h"

class TUnk801956D8_4;
class TGUIDisplayContext;

// ALetterBoxHudElement.h declares the same object with TINT m_iUnkD0 when
// it is included first; this header is used by units that call it
// m_uiUnkD0. Only one definition is active in a translation unit.
#ifndef GAME_ALETTERBOXHUDELEMENT_H
class AGUITextureFactory;
class AGUIRenderObject;

class TUnk801956D8 {
public:
    void Shutdown() __asm__("Shutdown__10AGUISystem");
    void ApplyHUDParams() __asm__("ApplyHUDParams__10AGUISystem");
    TINT Unk7F0365DC(const TInputInterface::InputEvent *a_pEvent) __asm__("OnButtonPress__10AGUISystemPCQ215TInputInterface10InputEvent");

    static TUnk801956D8 *ms_pSingleton __asm__("_t10TSingleton1Z10AGUISystem.ms_pSingleton");

    TUINT8 m_aUnk00[0x4];
    TUnk801956D8_4 *m_pUnk4; // 0x4: the screen dimensions at 0x6C/0x6E
    TUINT8 m_aUnk08[0x30];
    AGUITextureFactory *m_pUnk38; // 0x38
    TUINT8 m_aUnk3C[0x30];
    TINT16 m_iUnk6C;
    TINT16 m_iUnk6E;
    TUINT8 m_aUnk70[0x54];
    // 0xC4: two render objects (TUnk7F055728::Unk7F0566D0 draws one).
    AGUIRenderObject *m_apUnkC4[2];
    TGUIDisplayContext *m_pUnkCC; // 0xCC
    TUINT32 m_uiUnkD0; // 0xD0: 0xF while the main menu is active
    // Other units use the same pointer as the root TUnkGUIElement.
    TUnkGUIElement *GetRootElement() const { return (TUnkGUIElement *)m_pUnkCC; }
};
#endif

#endif
