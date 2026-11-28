#ifndef GAME_TUNKGUIELEMENT_H
#define GAME_TUNKGUIELEMENT_H

#include "toshi/Defines.h"

// Placeholders for the GUI classes the front-end states use, with only what
// they use. src/game/AGameState.cpp still has its own copy.

// A GUI element (OpenBarnyard's T2GUIElement; its constructor is
// fn_7F2AC23C): its vtable pointer comes after its first 0x48 bytes. The
// children are a list at 0x24.
class TUnkGUIElement {
public:
    // Takes the element out of its parent's list.
    void Unk7F2AC218() __asm__("fn_7F2AC218");
    // Inline: the front-end states clear the parent through the element's
    // address (AFrontEndSplashState's picture member).
    void RemoveFromParent()
    {
        Unk7F2AC218();
        m_pParent = TNULL;
    }
    // OpenBarnyard's names: a_pChild goes before or after the list's root.
    void AddChildTail(TUnkGUIElement *a_pChild) __asm__("fn_7F2AC310");
    void AddChildHead(TUnkGUIElement *a_pChild) __asm__("fn_7F2AC354");

    TUINT8 m_aUnk00[0x8];
    TUnkGUIElement *m_pParent; // 0x8
    TUINT8 m_aUnk0C[0x20];
    TINT m_iUnk2C;             // 0x2C
    TINT m_iUnk30;             // 0x30
    TUINT8 m_aUnk34[0xC];
    TUINT32 m_uiFlags;         // 0x40: 1 shown
    TUINT32 m_uiUnk44;         // 0x44

    virtual ~TUnkGUIElement();
    virtual void Unk1(TFLOAT a_fUnk);
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Unk14();
    virtual void SetVisible(TBOOL a_bVisible);
};

// A picture (0x68 bytes, code in game/Unk7F037D6C.cpp). Its destructor is
// renamed _._12TUnk7F03800C: AFrontEndSplashState has one as a member, and
// GCC can't destroy a member whose destructor has an __asm__ name.
class TUnk7F03800C : public TUnkGUIElement {
public:
    TUnk7F03800C() __asm__("fn_7F03800C");
    virtual ~TUnk7F03800C();

    void Unk7F038488() __asm__("fn_7F038488");
    // a_szName is a texture name ("bkg_...").
    void SetTexture(const TCHAR *a_szName) __asm__("fn_7F0380A4");

    TUINT32 m_uiUnk4C;         // 0x4C
    TUINT8 m_aUnk50[0x18];
};

// Kept in lbl_80196140 (as in AApplication.cpp): the root GUI element is at 0x4.
class TUnk7F2BA68C {
public:
    void *m_pUnk00;
    TUnkGUIElement *m_pRootElement; // 0x4
};
extern TUnk7F2BA68C *lbl_80196140;

#endif
