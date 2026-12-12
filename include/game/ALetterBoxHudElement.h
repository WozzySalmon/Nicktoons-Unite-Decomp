#ifndef GAME_ALETTERBOXHUDELEMENT_H
#define GAME_ALETTERBOXHUDELEMENT_H

#include "game/AHudElement.h"
#include "game/TUnk24.h"
#include "game/TUnk7F018898.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk8019565C.h"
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

    virtual TBOOL OnAttach() __asm__("fn_7F01C7B4");
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();

    static TBOOL Unk7F01C90C(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL Unk7F01C92C(void *a_pOwner, TINT *a_pData);

    void Unk0(TGUIDisplayContext *a_pContext, const TGUIRectangle &a_roRect, const TGUIColour &a_roColour) TSTRIPPED;

    TGenericListener m_oListener; // 0x18
    TINT m_iUnk2C;             // 0x2C
    TGUIRectangle m_oUnk30;    // 0x30: the top bar
    TGUIRectangle m_oUnk40;    // 0x40: the bottom bar
    TFLOAT m_fUnk50;           // 0x50
    TFLOAT m_fUnk54;           // 0x54
};

inline void ALetterBoxHudElement::Unk0(TGUIDisplayContext *a_pContext, const TGUIRectangle &a_roRect, const TGUIColour &a_roColour)
{
    a_pContext->Imp_DrawFilledRectangle(a_roRect.m_iX, a_roRect.m_iY, a_roRect.GetRight(), a_roRect.GetBottom(), a_roColour);
}

// The object at lbl_801956D8+4: the screen dimensions at 0x6C/0x6E
// and the letterbox event emitter at 0xC0.
class TUnk801956D8_4 {
public:
    // The screen's width as a float (the message box's constructor).
    TFLOAT GetWidth() const { return m_iUnk6C; }

    TUINT8 m_aUnk00[0x6C];
    TINT16 m_iUnk6C;
    TINT16 m_iUnk6E;
    TUINT8 m_aUnk70[0x50];
    TGenericEmitter m_oUnkC0; // 0xC0
};

// The object in lbl_801956D8: the GUI manager (as in AGameState.cpp).
// TUnk801956D8.h declares the same object with TUINT32 m_uiUnkD0 when it is
// included first; only one definition is active in a translation unit.
#ifndef GAME_TUNK801956D8_H
class AGUITextureFactory;
class AGUIRenderObject;

class TUnk801956D8 {
public:
    void Shutdown() __asm__("Shutdown__10AGUISystem");

    TUINT8 m_aUnk00[0x4];
    TUnk801956D8_4 *m_pUnk4;
    TUINT8 m_aUnk08[0x30];
    AGUITextureFactory *m_pUnk38; // 0x38
    TUINT8 m_aUnk3C[0x30];
    TINT16 m_iUnk6C;
    TINT16 m_iUnk6E;
    TUINT8 m_aUnk70[0x54];
    // 0xC4: two render objects (TUnk7F055728::Unk7F0566D0 draws one).
    AGUIRenderObject *m_apUnkC4[2];
    TGUIDisplayContext *m_pUnkCC; // 0xCC
    // Other units (AFrontEndSplashState, AGameState) use the same pointer as
    // the root TUnkGUIElement.
    TUnkGUIElement *GetRootElement() const { return (TUnkGUIElement *)m_pUnkCC; }
    TINT m_iUnkD0;                 // 0xD0

    static TUnk801956D8 *ms_pSingleton __asm__("_t10TSingleton1Z10AGUISystem.ms_pSingleton");
};
#endif

class TUnk801956C4 {
public:
    static void *ms_pValue __asm__("lbl_801956C4");
};

// The walk-bar's parent (game/TUnk7F017890.cpp): a TUnk7F018898-derived
// class (0xC4 bytes) whose constructor is fn_7F017890 and whose destructor
// is fn_7F01792C. Its vtable (lbl_80046618) overrides slots 6-10 and 12 of
// TUnk7F018898's. It shows a background ("WalkerBackground") and a bar
// ("WalkerBar") as four pictures.
class TUnk7F038C88;
class TUnk7F017890 : public TUnk7F018898 {
public:
    TUnk7F017890(void *a_pUnk);
    virtual ~TUnk7F017890();

    virtual TBOOL OnAttach() __asm__("fn_7F01795C");                  // slot 6
    virtual void OnDetach();                   // slot 7
    virtual TBOOL Show();                      // slot 8
    virtual void Hide();                       // slot 9
    virtual void Update(TFLOAT a_fDeltaTime);  // slot 10
    virtual void Unk7F0181B0(TINT a_iUnk);     // slot 12

    // Scale the background's and the bar's pictures to a_fFraction.
    void Unk7F018558(TFLOAT a_fFraction);
    void Unk7F0186C4(TFLOAT a_fFraction);

    TINT m_iUnk7C;                // 0x7C
    TFLOAT m_fUnk80;              // 0x80
    TINT m_iUnk84;                // 0x84: not set here
    ANTCharEntity *m_pUnk88;      // 0x88
    void *m_p8C;                  // 0x8C
    void *m_p90;                  // 0x90
    TUnk7F038C88 *m_pUnk94;       // 0x94
    TUnk7F038C88 *m_pUnk98;       // 0x98
    TINT m_iUnk9C;                // 0x9C: not set here
    TUnk7F038C88 *m_pUnkA0;       // 0xA0
    TUnk7F038C88 *m_pUnkA4;       // 0xA4
    TVector2 m_vUnkA8;            // 0xA8
    TFLOAT m_fUnkB0;              // 0xB0
    TFLOAT m_fUnkB4;              // 0xB4
    TFLOAT m_fUnkB8;              // 0xB8
    TFLOAT m_fUnkBC;              // 0xBC
    TFLOAT m_fUnkC0;              // 0xC0
};

// The JellyFishHarvester's walk-bar (game/TUnk7F01C4FC.cpp, vtable
// _vt.12TUnk7F01C4FC). AEnemyBoss keeps one as its HUD element and calls slot 12
// with 0 (attached) and 1 (damaged).
class TUnk7F01C4FC : public TUnk7F017890 {
public:
    TUnk7F01C4FC(void *a_pUnk) __asm__("fn_7F01C4FC");
    virtual ~TUnk7F01C4FC();

    // Ignores its object: tests whether the current sequence state is an
    // ASSeqState (the object pointer is in r3 at the call).
    TBOOL Unk7F019B70() __asm__("fn_7F019B70");
};

#endif
