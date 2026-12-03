#ifndef GAME_AGUISYSTEM_H
#define GAME_AGUISYSTEM_H

#include "toshi/TSingleton.h"
#include "toshi/TEvent.h"
#include "toshi/TPString8.h"
#include "toshi/TArray.h"
#include "toshi/TInputInterface.h"

class TGUIScreen;
class TGUIWidget;
class AGUIDisplayContext;
class AGUITextureFactory;
class AGUIAudioContext;
class AGUISoundFactory;
class AGUIInputContext;
class AGUIRenderObject;
class TNullResource;
class TUnkGUIElement;

// The game's GUI system (0xDC bytes, at AApplication+0x5C): OpenJPOG's and
// OpenBarnyard's AGUISystem. It owns the TGUI screen with the game's
// display, audio and input contexts, the two "ScreenSet1" render objects
// that draw it, and the root of the HUD's GUI elements. Its constructor
// keeps the pooled strings "ParkManager" and "Start", as in OpenBarnyard.
// Not a TTask here: the application calls Init, Update and Shutdown. The
// code is in src/game/AGUISystem.cpp; the other units still see it through
// TUnk801956D8 (game/TUnk801956D8.h, game/ALetterBoxHudElement.h).
class AGUISystem : public TSingleton<AGUISystem> {
public:
    // Two arrays of 8-byte items that nothing in this unit fills.
    struct Unk8 {
        TINT m_iUnk0;
        TINT m_iUnk4;
    };

    AGUISystem() __asm__("fn_7F035CA8");
    virtual ~AGUISystem();

    TBOOL Init() __asm__("fn_7F035F98");
    void Destroy() __asm__("fn_7F0363EC");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F03658C");
    // Gives a button press to the screen; tells if it was used when the
    // screen is not the top input manager.
    TBOOL OnButtonPress(const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F0365DC");
    void Shutdown() __asm__("fn_7F0366D4");
    // Shows a dialog on the screen (and gives it the focus), and hides it.
    void ShowDialog(TGUIWidget *a_pDialog, TBOOL a_bFocus) __asm__("fn_7F0366D8");
    void HideDialog(TGUIWidget *a_pDialog) __asm__("fn_7F036738");
    // OpenBarnyard's AGameState::HUDParams::Apply calls it.
    void ApplyHUDParams() __asm__("fn_7F03682C");

    // The listeners' callbacks.
    static TBOOL OnManagerMessage(void *a_pCaller, void *a_pOwner, void *a_pData) __asm__("fn_7F036668");
    static TBOOL OnFocusChange(void *a_pCaller, void *a_pOwner, void *a_pData) __asm__("fn_7F036778");
    static TBOOL OnScreenPaint(void *a_pCaller, void *a_pOwner, void *a_pData) __asm__("fn_7F036780");
    // The GUI elements' visibility hook: an element shows when one of its
    // bits at 0x44 is set in m_uiVisibleMask.
    static TBOOL IsElementVisible(TUnkGUIElement *a_pElement) __asm__("fn_7F036864");

    TGUIScreen *m_pScreen;                      // 0x4
    TINT m_iUnk8;                               // 0x8
    TUINT8 m_aUnkC[0x20];                       // 0xC
    TINT m_iUnk2C;                              // 0x2C
    TINT m_iUnk30;                              // 0x30
    AGUIDisplayContext *m_pDisplayContext;      // 0x34
    AGUITextureFactory *m_pTextureFactory;      // 0x38
    AGUIAudioContext *m_pAudioContext;          // 0x3C
    AGUISoundFactory *m_pSoundFactory;          // 0x40
    AGUIInputContext *m_pInputContext;          // 0x44
    TGenericListener m_oManagerMessageListener; // 0x48
    TGenericListener m_oScreenPaintListener;    // 0x5C
    TGenericListener m_oFocusChangeListener;    // 0x70
    TNullResource *m_pNullResource;             // 0x84
    TPString8 m_aStrings[2];                    // 0x88
    TArray<Unk8> m_aUnk90;                      // 0x90
    TArray<Unk8> m_aUnkA0;                      // 0xA0
    TINT m_aUnkB0[5];                           // 0xB0
    AGUIRenderObject *m_apRenderObjects[2];     // 0xC4
    TUnkGUIElement *m_pRootElement;             // 0xCC
    TUINT32 m_uiVisibleMask;                    // 0xD0: 0xF at first
    TUnkGUIElement *m_pUnkD4;                   // 0xD4
};

#endif
