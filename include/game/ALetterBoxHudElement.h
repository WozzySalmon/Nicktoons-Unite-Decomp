#ifndef GAME_ALETTERBOXHUDELEMENT_H
#define GAME_ALETTERBOXHUDELEMENT_H

#include "game/AHudElement.h"
#include "game/AHudRecord.h"
#include "game/APictureHudElement.h"
#include "game/T2GUIElement.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"
#include "toshi/TEvent.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIRectangle.h"

// The black bars above and below the picture during a scripted sequence
// (OpenBarnyard's HUD/ALetterBoxHudElement.h). This version listens to a
// GUI event instead of owning two GUI elements. 0x58 bytes; the code is in
// src/game/ALetterBoxHudElement.cpp.
class ALetterBoxHudElement : public AHudElement {
    TDECLARE_CLASS();

public:
    ALetterBoxHudElement(TFLOAT a_fUnk0 = 0.5625f, TFLOAT a_fUnk1 = 0.5625f);
    virtual ~ALetterBoxHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();

    static TBOOL DrawCallback(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL Draw(void *a_pOwner, TINT *a_pData);

    void Unk0(TGUIDisplayContext *a_pContext, const TGUIRectangle &a_roRect, const TGUIColour &a_roColour) TSTRIPPED;

    TGenericListener m_oListener; // 0x18
    TINT m_iUnk2C;             // 0x2C
    TGUIRectangle m_oTopBar;    // 0x30: the top bar
    TGUIRectangle m_oBottomBar;    // 0x40: the bottom bar
    TFLOAT m_fTopRatio;           // 0x50
    TFLOAT m_fBottomRatio;           // 0x54
};

inline void ALetterBoxHudElement::Unk0(TGUIDisplayContext *a_pContext, const TGUIRectangle &a_roRect, const TGUIColour &a_roColour)
{
    a_pContext->Imp_DrawFilledRectangle(a_roRect.m_iX, a_roRect.m_iY, a_roRect.GetRight(), a_roRect.GetBottom(), a_roColour);
}

// The object at g_pGUISystem+4: the screen dimensions at 0x6C/0x6E
// and the letterbox event emitter at 0xC0.
class AGUIScreenView {
public:
    // The screen's width as a float (the message box's constructor).
    TFLOAT GetWidth() const { return m_iWidth; }

    TUINT8 m_aUnk00[0x6C];
    TINT16 m_iWidth;
    TINT16 m_iHeight;
    TUINT8 m_aUnk70[0x50];
    TGenericEmitter m_oDrawEmitter; // 0xC0
};

// The object in g_pGUISystem: the GUI manager (as in AGameState.cpp).
// AGUISystemView.h declares the same object with TUINT32 m_uiVisibilityMask when it is
// included first; only one definition is active in a translation unit.
#ifndef GAME_AGUISYSTEMVIEW_H
class AGUITextureFactory;
class AGUIRenderObject;

class AGUISystemView {
public:
    void Shutdown() __asm__("Shutdown__10AGUISystem");

    TUINT8 m_aUnk00[0x4];
    AGUIScreenView *m_pUnk4;
    TUINT8 m_aUnk08[0x30];
    AGUITextureFactory *m_pUnk38; // 0x38
    TUINT8 m_aUnk3C[0x30];
    TINT16 m_iUnk6C;
    TINT16 m_iUnk6E;
    TUINT8 m_aUnk70[0x54];
    // 0xC4: two render objects (ARenderer::RenderGUIObject draws one).
    AGUIRenderObject *m_apUnkC4[2];
    TGUIDisplayContext *m_pUnkCC; // 0xCC
    // Other units (AFrontEndSplashState, AGameState) use the same pointer as
    // the root T2GUIElement.
    T2GUIElement *GetRootElement() const { return (T2GUIElement *)m_pUnkCC; }
    TINT m_iVisibilityMask;                 // 0xD0

    static AGUISystemView *ms_pSingleton __asm__("_t10TSingleton1Z10AGUISystem.ms_pSingleton");
};
#endif

class ATitleFont {
public:
    static void *ms_pValue __asm__("g_pMediumFont");
};

// The walk-bar's parent (game/AWalkBarHudElement.cpp): a APictureHudElement-derived
// class (0xC4 bytes) whose constructor is AWalkBarHudElement::AWalkBarHudElement and whose
// destructor is AWalkBarHudElement::~AWalkBarHudElement. Its vtable (lbl_80046618) overrides slots
// 6-10 and 12 of APictureHudElement's. It shows a background ("WalkerBackground") and a bar
// ("WalkerBar") as four pictures.
class AGUIPicture;
class AWalkBarHudElement : public APictureHudElement {
public:
    AWalkBarHudElement(void *a_pUnk);
    virtual ~AWalkBarHudElement();

    virtual TBOOL OnAttach();                  // slot 6
    virtual void OnDetach();                   // slot 7
    virtual TBOOL Show();                      // slot 8
    virtual void Hide();                       // slot 9
    virtual void Update(TFLOAT a_fDeltaTime);  // slot 10
    virtual void ShowElement(TINT a_iUnk);     // slot 12

    // Scale the background's and the bar's pictures to a_fFraction.
    void SetBackgroundFraction(TFLOAT a_fFraction);
    void SetBarFraction(TFLOAT a_fFraction);

    TINT m_iUnk7C;                // 0x7C
    TFLOAT m_fUnk80;              // 0x80
    TINT m_iUnk84;                // 0x84: not set here
    ANTCharEntity *m_pTrackedCharacter;      // 0x88
    void *m_pBarX;                  // 0x8C
    void *m_pBarY;                  // 0x90
    AGUIPicture *m_pBackgroundTop;       // 0x94
    AGUIPicture *m_pBackgroundBottom;       // 0x98
    TINT m_iUnk9C;                // 0x9C: not set here
    AGUIPicture *m_pRightBar;       // 0xA0
    AGUIPicture *m_pLeftBar;       // 0xA4
    TVector2 m_vBarUVSize;            // 0xA8
    TFLOAT m_fBarWidth;              // 0xB0
    TFLOAT m_fRightBarX;              // 0xB4
    TFLOAT m_fRightBarY;              // 0xB8
    TFLOAT m_fLeftBarX;              // 0xBC
    TFLOAT m_fLeftBarY;              // 0xC0
};

// The JellyFishHarvester's walk-bar (game/AHarvesterWalkBar.cpp, vtable
// _vt.17AHarvesterWalkBar). AEnemyBoss keeps one as its HUD element and calls slot 12
// with 0 (attached) and 1 (damaged).
class AHarvesterWalkBar : public AWalkBarHudElement {
public:
    AHarvesterWalkBar(void *a_pUnk);
    virtual ~AHarvesterWalkBar();

    // Ignores its object: tests whether the current sequence state is an
    // ASSeqState (the object pointer is in r3 at the call).
    TBOOL IsNotInSequence();
};

#endif
