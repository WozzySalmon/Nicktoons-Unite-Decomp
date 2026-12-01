#ifndef GAME_ALETTERBOXHUDELEMENT_H
#define GAME_ALETTERBOXHUDELEMENT_H

#include "game/AHudElement.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80196100.h"
#include "toshi/TEvent.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIRectangle.h"

// The black bars above and below the picture during a scripted sequence
// (OpenBarnyard's HUD/ALetterBoxHudElement.h). This version listens to a
// GUI event instead of owning two GUI elements. 0x58 bytes; the code is in
// src/game/ALetterBoxHudElement.cpp (was game/Unk7F01C4FC.cpp).
class ALetterBoxHudElement : public AHudElement {
    TDECLARE_CLASS();

public:
    ALetterBoxHudElement(TFLOAT a_fUnk0 = 0.5625f, TFLOAT a_fUnk1 = 0.5625f);
    virtual ~ALetterBoxHudElement();

    virtual TBOOL OnAttach() __asm__("fn_7F01C7B4");
    virtual void OnDetach() __asm__("fn_7F01C878");
    virtual TBOOL Show() __asm__("fn_7F01C87C");
    virtual void Hide() __asm__("fn_7F01C8D4");

    static TBOOL Unk7F01C90C(void *a_pCaller, void *a_pOwner, void *a_pData) __asm__("fn_7F01C90C");
    TBOOL Unk7F01C92C(void *a_pOwner, TINT *a_pData) __asm__("fn_7F01C92C");

    void Unk0(TGUIDisplayContext *a_pContext, const TGUIRectangle &a_roRect, const TGUIColour &a_roColour)
    {
        a_pContext->Imp_DrawFilledRectangle(a_roRect.m_iX, a_roRect.m_iY, a_roRect.GetRight(), a_roRect.GetBottom(), a_roColour);
    }

    TGenericListener m_oListener; // 0x18
    TINT m_iUnk2C;             // 0x2C
    TGUIRectangle m_oUnk30;    // 0x30: the top bar
    TGUIRectangle m_oUnk40;    // 0x40: the bottom bar
    TFLOAT m_fUnk50;           // 0x50
    TFLOAT m_fUnk54;           // 0x54
};

// The object at lbl_801956D8+4: the screen dimensions at 0x6C/0x6E
// and the letterbox event emitter at 0xC0.
class TUnk801956D8_4 {
public:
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

class TUnk801956D8 {
public:
    void Shutdown() __asm__("fn_7F0366D4");

    TUINT8 m_aUnk00[0x4];
    TUnk801956D8_4 *m_pUnk4;
    TUINT8 m_aUnk08[0x30];
    AGUITextureFactory *m_pUnk38; // 0x38
    TUINT8 m_aUnk3C[0x30];
    TINT16 m_iUnk6C;
    TINT16 m_iUnk6E;
    TUINT8 m_aUnk70[0x5C];
    TGUIDisplayContext *m_pUnkCC; // 0xCC
    // Other units (AFrontEndSplashState, AGameState) use the same pointer as
    // the root TUnkGUIElement.
    TUnkGUIElement *GetRootElement() const { return (TUnkGUIElement *)m_pUnkCC; }
    TINT m_iUnkD0;                 // 0xD0

    static TUnk801956D8 *ms_pSingleton __asm__("lbl_801956D8");
};
#endif

class TUnk801956C4 {
public:
    static void *ms_pValue __asm__("lbl_801956C4");
};

// A 0x24-byte record passed to fn_7F018998 by value.
struct TUnk24 {
    void *m_p00;
    const TCHAR *m_p04;
    void *m_p08;
    void *m_p0C;
    void *m_p10;
    void *m_p14;
    void *m_p18;
    void *m_p1C;
    void *m_p20;
};

// The walk-bar's parent (game/Unk7F016E88.cpp, not decompiled): an
// AHudElement-derived class whose constructor is fn_7F017890 (it calls
// fn_7F018898, its own parent's) and whose destructor is fn_7F01792C. Only
// what the walk-bar and AEnemyBoss use.
class TUnk7F017890 : public AHudElement {
public:
    TUnk7F017890(void *a_pUnk) __asm__("fn_7F017890");
    virtual ~TUnk7F017890();

    // Its vtable (lbl_80046618) overrides AHudElement's slots 6-10 and
    // adds 12 and 13; the walk-bar's is the same but for its destructor.
    virtual TBOOL OnAttach() __asm__("fn_7F01795C");                  // slot 6
    virtual void OnDetach() __asm__("fn_7F018020");                   // slot 7
    virtual TBOOL Show() __asm__("fn_7F018170");                      // slot 8
    virtual void Hide() __asm__("fn_7F018190");                       // slot 9
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F018458");  // slot 10
    virtual void Unk7F0181B0(TINT a_iUnk) __asm__("fn_7F0181B0"); // slot 12
    // Returns the word at 0x18.
    virtual void *Unk7F019BCC() __asm__("fn_7F019BCC"); // slot 13

    void Unk7F018998(TUnk24 a_oRecord) __asm__("fn_7F018998");

    TUINT8 m_aUnk18[0x8C - 0x18]; // 0x18
    void *m_p8C;                  // 0x8C
    void *m_p90;                  // 0x90
    TUINT8 m_aUnk94[0x30];        // 0x94
};

// A second class in this file: the JellyFishHarvester's walk-bar (vtable
// lbl_80046D98). Its constructor and destructor are the first two functions
// of the unit. AEnemyBoss keeps one as its HUD element and calls slot 12
// with 0 (attached) and 1 (damaged).
class TUnk7F01C4FC : public TUnk7F017890 {
public:
    TUnk7F01C4FC(void *a_pUnk) __asm__("fn_7F01C4FC");
    virtual ~TUnk7F01C4FC();

    // Ignores its object: tests whether the current sequence state is an
    // ASSeqState (the object pointer is in r3 at the call).
    TBOOL Unk7F019B70() __asm__("fn_7F019B70");
};

extern TCHAR lbl_80046D84[] __asm__("lbl_80046D84");

#endif
