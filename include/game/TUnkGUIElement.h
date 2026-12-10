#ifndef GAME_TUNKGUIELEMENT_H
#define GAME_TUNKGUIELEMENT_H

#include "toshi/Defines.h"
#include "toshi/T2GUITransform.h"
#include "toshi/TVector2.h"

// Placeholders for the GUI classes the front-end states and AGameState use,
// with only what they use.

// A GUI element (OpenBarnyard's T2GUIElement; its constructor is
// fn_7F2AC23C, its vtable lbl_800B07E8 with 11 slots): its vtable pointer
// comes after its first 0x48 bytes. The element is a list node (next at
// 0x0, previous at 0x4, as OpenBarnyard's T2GUIElementNode), and its
// children are a list whose root is at 0x24.
// A node of a GUI list (OpenBarnyard's T2GUIElementNode, without the virtual
// destructor): the element's first 8 bytes, and the root of its children at
// 0x24. Code in game/TUnkGUIElement.cpp.
class TUnkGUIElementNode {
public:
    TUnkGUIElementNode();
    ~TUnkGUIElementNode();
    // Takes the node out of its list.
    void Unlink();
    // Link the node in after (LinkBefore) or before (LinkAfter) a_rNode.
    void LinkBefore(TUnkGUIElementNode &a_rNode);
    void LinkAfter(TUnkGUIElementNode &a_rNode);

    TUnkGUIElementNode *m_pNext; // 0x0
    TUnkGUIElementNode *m_pPrev; // 0x4
};

class TUnkGUIElement : public TUnkGUIElementNode {
public:
    TUnkGUIElement();
    // Takes the element out of its parent's list.
    void Unk7F2AC218() TSTRIPPED;
    // Inline (OpenBarnyard's RemoveSelf): the front-end states clear the
    // parent through the element's address (AFrontEndSplashState's picture
    // member).
    void RemoveFromParent() TSTRIPPED;
    // OpenBarnyard's names. fn_7F2AC310 links the child in before the root
    // (as the root's previous node; OpenBarnyard's LinkAfter), fn_7F2AC354
    // after it (LinkBefore). Tick and Render walk the children backwards
    // from the root's previous node, so AddChildHead's children come first
    // and are drawn below the others.
    void AddChildHead(TUnkGUIElement *a_pChild);
    void AddChildTail(TUnkGUIElement *a_pChild);
    // The first child (TNULL: none) and the one after a_pChild.
    TUnkGUIElement *GetFirstChild();
    TUnkGUIElement *GetNextChild(TUnkGUIElement *a_pChild);
    // Link a_pChild1 in before or after a_pChild2 (OpenBarnyard's LinkChildBefore).
    void Unk7F2AC398(TUnkGUIElement *a_pChild1, TUnkGUIElement *a_pChild2);
    void Unk7F2AC3C0(TUnkGUIElement *a_pChild1, TUnkGUIElement *a_pChild2);
    void Unk7F2AC9D8(TFLOAT a_fWidth, TFLOAT a_fHeight) TSTRIPPED;
    // The base class's GetDimensions (fn_7F2AC9C4), slot 5; Unk7F2AC9D8 is
    // its SetDimensions. Calls on a member object go straight to them.
    void Unk7F2AC9C4(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) TSTRIPPED;
    // Offsets of the element inside its parent (fourth argument unused here).
    void Unk7F2AC944(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ);
    // The transform from the element's own coordinates to the screen's
    // (OpenBarnyard's GetScreenTransform and GetInvScreenTransform).
    void Unk7F2ACABC(T2GUITransform &a_rOutTransform);
    void Unk7F2ACF88(T2GUITransform &a_rOutTransform);
    // Inline: AGameState::SetColourIndex loads the element once and shares
    // the store.
    void SetFlag(TUINT32 a_uiFlag, TBOOL a_bSet) TSTRIPPED;

    // OpenBarnyard's SetAttachment (anchor at 0x2C, pivot at 0x30) and Show.
    void SetAttachment(TINT a_iAnchor, TINT a_iPivot) TSTRIPPED;
    // OpenBarnyard's SetColour (the colour at 0x3C).
    void SetColour(TUINT32 a_uiColour) TSTRIPPED;
    void Show() TSTRIPPED;

    // The colour at 0x3C as 0 to 1 floats, and the same with one part
    // replaced (game/TUnk80195DE0.cpp).
    // OpenBarnyard's T2GUIElement::GetTransform.
    T2GUITransform &GetTransform() TSTRIPPED;
    void GetColour(TFLOAT *a_pfR, TFLOAT *a_pfG, TFLOAT *a_pfB, TFLOAT *a_pfA);
    void SetAlpha(TFLOAT a_fAlpha);
    TFLOAT GetAlpha();
    void SetRGB(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB);

    // A hook every visibility test asks first (TNULL: none), then flag 1.
    TBOOL IsVisible() TSTRIPPED;
    static TBOOL (*ms_pfnIsVisible)(TUnkGUIElement *a_pElement);

    TUnkGUIElement *m_pParent; // 0x8
    T2GUITransform m_oTransform;     // 0x0C
    TUnkGUIElementNode m_oChildren;  // 0x24: the root of the children
    TINT m_iUnk2C;             // 0x2C
    TINT m_iUnk30;             // 0x30
    TFLOAT m_fUnk34;           // 0x34
    union {
        TFLOAT m_fUnk38; // 0x38
        TINT m_iUnk38;
    };
    TINT m_iUnk3C;             // 0x3C: colour index of the loading screen's text
    TUINT32 m_uiFlags;         // 0x40: 1 shown (Render tests it)
    TUINT32 m_uiUnk44;         // 0x44

    virtual ~TUnkGUIElement();
    // Ticks the children (Tick__14TUnkGUIElementf, formerly fn_7F2AC424).
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Unk2();
    // Draws the element and its children when shown (fn_7F2AC85C).
    virtual void Render();
    virtual void Unk4();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // The corners of the element: half the size, negated and not.
    virtual void GetMins(TFLOAT &a_rfX, TFLOAT &a_rfY);
    virtual void GetMaxs(TFLOAT &a_rfX, TFLOAT &a_rfY);
    // Sets or clears flag 2 (OpenBarnyard's FLAGS_FOCUSED).
    virtual void SetFocus(TBOOL a_bFocused);
    // IsPointInside (fn_7F2ACFD4): tells if the point (two floats) is inside.
    virtual TBOOL Unk10(const TFLOAT *a_pfPoint);

    // A stand-in for a function the original linker removed: its 0.5f is
    // the last constant in TUnkGUIElement.cpp's .rodata.
    static TFLOAT UnkStripped() TSTRIPPED;
};

inline T2GUITransform &TUnkGUIElement::GetTransform() { return m_oTransform; }

inline void TUnkGUIElement::Unk7F2AC9D8(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    TUnkGUIElement::SetDimensions(a_fWidth, a_fHeight);
}

inline void TUnkGUIElement::Unk7F2AC9C4(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    TUnkGUIElement::GetDimensions(a_rfWidth, a_rfHeight);
}

inline void TUnkGUIElement::Unk7F2AC218()
{
    Unlink();
}

inline void TUnkGUIElement::RemoveFromParent()
{
    Unk7F2AC218();
    m_pParent = TNULL;
}

inline void TUnkGUIElement::SetFlag(TUINT32 a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet == TTRUE)
        m_uiFlags |= a_uiFlag;
    else
        m_uiFlags &= ~a_uiFlag;
}

inline void TUnkGUIElement::SetColour(TUINT32 a_uiColour)
{
    m_iUnk3C = a_uiColour;
}

inline void TUnkGUIElement::SetAttachment(TINT a_iAnchor, TINT a_iPivot)
{
    m_iUnk2C = a_iAnchor;
    m_iUnk30 = a_iPivot;
}

inline void TUnkGUIElement::Show()
{
    m_uiFlags |= 1;
}

inline TBOOL TUnkGUIElement::IsVisible()
{
    if (ms_pfnIsVisible && !ms_pfnIsVisible(this))
        return TFALSE;
    return m_uiFlags & 1;
}

// The GUI elements with data after the vptr: the compiler puts the vptr at
// 0x48, so these members begin at 0x4C in the derived object.
class TUnk7F204B5CData : public TUnkGUIElement {
public:
    TUINT8 m_aUnk4C[0x28]; // 0x4C..0x73
    TFLOAT m_fUnk74;       // 0x74: walk-bar scale
    TUINT8 m_aUnk78[0x8];  // 0x78..0x7F
    TFLOAT m_fUnk80;       // 0x80: walk-bar scale
    TFLOAT m_fUnk84;       // 0x84: walk-bar scale
    TUINT8 m_aUnk88[0xC]; // 0x88..0x93
    TINT m_iUnk94;        // 0x94: colour index
};

// A GUI element with 9 more slots (0x58 bytes, in game/Unk7F037D6C.cpp:
// constructor fn_7F038B90, vtable lbl_80049418), the base of the text box
// and of AGameState's rectangle. Its slots 11 to 14 do nothing here.
class TUnk7F038B90 : public TUnkGUIElement {
public:
    TUnk7F038B90();
    virtual ~TUnk7F038B90();

    virtual void Unk11();
    virtual void Unk12();
    // The text box's takes a time (fn_7F215A10).
    virtual void Unk13(TFLOAT a_fUnk);
    // Tells what a_puiFlags holds: 2 if bit 0x20 is set, 1 for 0x10, else 0
    // (fn_7F038C18).
    virtual TINT Unk14(const TUINT32 *a_puiFlags);
    // Stores a_bEnabled at 0x54 (fn_7F038C5C); the text box also switches
    // its colour between 0x00FF00FF and the dimmer 0x007F00FF.
    virtual void SetEnabled(TBOOL a_bEnabled);
    // Return 0 and two constants of .rodata (lbl_800494C8, lbl_800494CC);
    // the menu entries return their size or margins. Inline: the original
    // writes them (and their 0.0f constants) after the vtable.
    virtual TINT Unk16() { return 0; }
    virtual TFLOAT Unk17() { return 0.0f; }
    virtual TFLOAT Unk18() { return 0.0f; }
    virtual void Unk19(TFLOAT a_fWidth) {}

    // Links the element into a_pOther's ring, after it.
    void Unk7F038C40(TUnk7F038B90 *a_pOther);

    TUnk7F038B90 *m_pUnk4C;  // 0x4C: the next in the ring (the element itself at first)
    TUnk7F038B90 *m_pUnk50;  // 0x50: the previous one
    TBOOL m_bEnabled;  // 0x54: TTRUE at first
};

// A picture (0x68 bytes, code in game/Unk7F037D6C.cpp). Its destructor is
// renamed _._12TUnk7F03800C: AFrontEndSplashState has one as a member, and
// GCC can't destroy a member whose destructor has an __asm__ name.
class TUnk7F2AE338;

class TUnk7F03800C : public TUnkGUIElement {
public:
    TUnk7F03800C();
    virtual ~TUnk7F03800C();

    void Unk7F038488();
    // Loads the texture library "data/matlibs/<a_szName>.ttl" into 0x4C
    // (with lbl_80195708 set, which nothing does, "<name>16<ext>.ttl").
    void Unk7F038550(const TCHAR *a_szName);
    // a_szName is a texture name ("bkg_...").
    void SetTexture(const TCHAR *a_szName);

    TUINT32 m_uiUnk4C;         // 0x4C: the texture library
    union {
        TUINT8 m_aUnk50[0x18];
        TUnk7F2AE338 *m_apUnk50[6]; // 0x50: the six pictures (SetTexture)
    };
};

// Kept in lbl_80196140 (as in AApplication.cpp): the root GUI element is at 0x4.
class TUnk7F038FFC;
class TUnk7F2BA68C {
public:
    void *m_pUnk00;
    TUnkGUIElement *m_pRootElement; // 0x4
    void SetUnk00(TUnk7F038FFC *a_pUnk) __asm__("fn_7F2BA828");
    TUnk7F038FFC *GetUnk00() __asm__("fn_7F2BA830");
    // Push and pop the element's transform (fn_7F2BA8DC, fn_7F2BAA34): the
    // second and third are where the element sits in its parent and its own
    // centre.
    void PushTransform(const T2GUITransform &a_rTransform, const TVector2 &a_rAnchorPos, const TVector2 &a_rPivotPos)
        __asm__("fn_7F2BA8DC");
    void PopTransform() __asm__("fn_7F2BAA34");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F2BA838");
};
extern TUnk7F2BA68C *lbl_80196140;

// Screen bounds in lbl_801956DC/E0/E4/E8, used by the GUI's scroll helpers.
extern TINT lbl_801956DC;
extern TINT lbl_801956E0;
extern TINT lbl_801956E4;
extern TINT lbl_801956E8;

#endif
