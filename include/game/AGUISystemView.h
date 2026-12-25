#ifndef GAME_AGUISYSTEMVIEW_H
#define GAME_AGUISYSTEMVIEW_H

#include "toshi/TInputInterface.h"

// The GUI system (OpenBarnyard's AGUISystem), only as far as its HUD user
// needs: ApplyHUDParams is AGUISystem::ApplyHUDParams, the singleton is at g_pGUISystem.
#include "game/T2GUIElement.h"

class AGUIScreenView;
class TGUIDisplayContext;

// ALetterBoxHudElement.h declares the same object with TINT m_iVisibilityMask when
// it is included first; this header is used by units that call it
// m_uiVisibilityMask. Only one definition is active in a translation unit.
#ifndef GAME_ALETTERBOXHUDELEMENT_H
class AGUITextureFactory;
class AGUIRenderObject;

class AGUISystemView {
public:
    void Shutdown() __asm__("Shutdown__10AGUISystem");
    void ApplyHUDParams() __asm__("ApplyHUDParams__10AGUISystem");
    TINT OnButtonPress(const TInputInterface::InputEvent *a_pEvent) __asm__("OnButtonPress__10AGUISystemPCQ215TInputInterface10InputEvent");

    static AGUISystemView *ms_pSingleton __asm__("_t10TSingleton1Z10AGUISystem.ms_pSingleton");

    TUINT8 m_aUnk00[0x4];
    AGUIScreenView *m_pUnk4; // 0x4: the screen dimensions at 0x6C/0x6E
    TUINT8 m_aUnk08[0x30];
    AGUITextureFactory *m_pUnk38; // 0x38
    TUINT8 m_aUnk3C[0x30];
    TINT16 m_iUnk6C;
    TINT16 m_iUnk6E;
    TUINT8 m_aUnk70[0x54];
    // 0xC4: two render objects (ARenderer::RenderGUIObject draws one).
    AGUIRenderObject *m_apUnkC4[2];
    TGUIDisplayContext *m_pUnkCC; // 0xCC
    TUINT32 m_uiVisibilityMask; // 0xD0: 0xF while the main menu is active
    // Other units use the same pointer as the root T2GUIElement.
    T2GUIElement *GetRootElement() const { return (T2GUIElement *)m_pUnkCC; }
};
#endif

#endif
