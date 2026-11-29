#ifndef GAME_ALETTERBOXHUDELEMENT_H
#define GAME_ALETTERBOXHUDELEMENT_H

#include "game/AHudElement.h"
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
class TUnk801956D8 {
public:
    TUINT8 m_aUnk00[0x4];
    TUnk801956D8_4 *m_pUnk4;
    TUINT8 m_aUnk08[0x64];
    TINT16 m_iUnk6C;
    TINT16 m_iUnk6E;
    TUINT8 m_aUnk70[0x5C];
    TGUIDisplayContext *m_pUnkCC;

    static TUnk801956D8 *ms_pSingleton __asm__("lbl_801956D8");
};

// The text table in lbl_80196100 (as in AFrontEndSplashState.cpp).
class TUnk80196100 {
public:
    void *GetStringPtr(TINT a_iIndex) __asm__("fn_7F2AF660");

    static TUnk80196100 *ms_pSingleton __asm__("lbl_80196100");
};

// The object in lbl_8019565C; fn_7F01C4FC reads its member at 0x1C.
class TUnk8019565C {
public:
    TUINT8 m_aUnk00[0x1C];
    void *m_pUnk1C;

    static TUnk8019565C *ms_pSingleton __asm__("lbl_8019565C");
};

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

// A second class in this file: the JellyFishHarvester's walk-bar, a
// AFloatHudElement-derived class (vtable lbl_80046D98). Its ctor and dtor
// are the first two functions of the unit.
class TUnk7F01C4FC {
public:
    TUnk7F01C4FC(void *a_pUnk) __asm__("fn_7F01C4FC");
    void Unk7F01C614() __asm__("fn_7F01C614");

    void Unk7F017890(void *a_pUnk) __asm__("fn_7F017890");
    void Unk7F01792C() __asm__("fn_7F01792C");
    void Unk7F018998(TUnk24 a_oRecord) __asm__("fn_7F018998");

    void *m_pVTable;
    TUINT8 m_aUnk04[0x88];
    void *m_p8C;
    void *m_p90;
    TUINT8 m_aUnk94[0x30];
};

extern TCHAR lbl_80046D84[] __asm__("lbl_80046D84");
extern TCHAR lbl_80046D98[] __asm__("lbl_80046D98");

#endif
