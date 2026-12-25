#ifndef GAME_T2GUIELEMENT_H
#define GAME_T2GUIELEMENT_H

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
// 0x24. Code in game/T2GUIElement.cpp.
class T2GUIElementNode {
public:
    T2GUIElementNode();
    ~T2GUIElementNode();
    // Takes the node out of its list.
    void Unlink();
    // Link the node in after (LinkBefore) or before (LinkAfter) a_rNode.
    void LinkBefore(T2GUIElementNode &a_rNode);
    void LinkAfter(T2GUIElementNode &a_rNode);

    T2GUIElementNode *m_pNext; // 0x0
    T2GUIElementNode *m_pPrev; // 0x4
};

class T2GUIElement : public T2GUIElementNode {
public:
    T2GUIElement();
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
    void AddChildHead(T2GUIElement *a_pChild);
    void AddChildTail(T2GUIElement *a_pChild);
    // The first child (TNULL: none) and the one after a_pChild.
    T2GUIElement *GetFirstChild();
    T2GUIElement *GetNextChild(T2GUIElement *a_pChild);
    // Link a_pChild1 in before or after a_pChild2 (OpenBarnyard's LinkChildBefore).
    void InsertChildBefore(T2GUIElement *a_pChild1, T2GUIElement *a_pChild2);
    void InsertChildAfter(T2GUIElement *a_pChild1, T2GUIElement *a_pChild2);
    void Unk7F2AC9D8(TFLOAT a_fWidth, TFLOAT a_fHeight) TSTRIPPED;
    // The base class's GetDimensions (fn_7F2AC9C4), slot 5; Unk7F2AC9D8 is
    // its SetDimensions. Calls on a member object go straight to them.
    void Unk7F2AC9C4(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) TSTRIPPED;
    // Offsets of the element inside its parent (fourth argument unused here).
    void SetTransform(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ);
    // The transform from the element's own coordinates to the screen's
    // (OpenBarnyard's GetScreenTransform and GetInvScreenTransform).
    void GetScreenTransform(T2GUITransform &a_rOutTransform);
    void GetInvScreenTransform(T2GUITransform &a_rOutTransform);
    // Inline: AGameState::SetColourIndex loads the element once and shares
    // the store.
    void SetFlag(TUINT32 a_uiFlag, TBOOL a_bSet) TSTRIPPED;

    // OpenBarnyard's SetAttachment (anchor at 0x2C, pivot at 0x30) and Show.
    void SetAttachment(TINT a_iAnchor, TINT a_iPivot) TSTRIPPED;
    // OpenBarnyard's SetColour (the colour at 0x3C).
    void SetColour(TUINT32 a_uiColour) TSTRIPPED;
    void Show() TSTRIPPED;

    // The colour at 0x3C as 0 to 1 floats, and the same with one part
    // replaced (game/AInGameHud.cpp).
    // OpenBarnyard's T2GUIElement::GetTransform.
    T2GUITransform &GetTransform() TSTRIPPED;
    void GetColour(TFLOAT *a_pfR, TFLOAT *a_pfG, TFLOAT *a_pfB, TFLOAT *a_pfA);
    void SetAlpha(TFLOAT a_fAlpha);
    TFLOAT GetAlpha();
    void SetRGB(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB);

    // A hook every visibility test asks first (TNULL: none), then flag 1.
    TBOOL IsVisible() TSTRIPPED;
    static TBOOL (*ms_pfnIsVisible)(T2GUIElement *a_pElement);

    T2GUIElement *m_pParent; // 0x8
    T2GUITransform m_oTransform;     // 0x0C
    T2GUIElementNode m_oChildren;  // 0x24: the root of the children
    TINT m_iAnchor;             // 0x2C
    TINT m_iPivot;             // 0x30
    TFLOAT m_fWidth;           // 0x34
    union {
        TFLOAT m_fHeight; // 0x38
        TINT m_iUnk38;
    };
    TINT m_iColour;             // 0x3C: colour index of the loading screen's text
    TUINT32 m_uiFlags;         // 0x40: 1 shown (Render tests it)
    TUINT32 m_uiVisibilityMask;         // 0x44

    virtual ~T2GUIElement();
    // Ticks the children (Tick__12T2GUIElementf, formerly fn_7F2AC424).
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void PreRender();
    // Draws the element and its children when shown (fn_7F2AC85C).
    virtual void Render();
    virtual void PostRender();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // The corners of the element: half the size, negated and not.
    virtual void GetMins(TFLOAT &a_rfX, TFLOAT &a_rfY);
    virtual void GetMaxs(TFLOAT &a_rfX, TFLOAT &a_rfY);
    // Sets or clears flag 2 (OpenBarnyard's FLAGS_FOCUSED).
    virtual void SetFocus(TBOOL a_bFocused);
    // IsPointInside (fn_7F2ACFD4): tells if the point (two floats) is inside.
    virtual TBOOL IsPointInside(const TFLOAT *a_pfPoint);

    // A stand-in for a function the original linker removed: its 0.5f is
    // the last constant in T2GUIElement.cpp's .rodata.
    static TFLOAT UnkStripped() TSTRIPPED;
};

inline T2GUITransform &T2GUIElement::GetTransform() { return m_oTransform; }

inline void T2GUIElement::Unk7F2AC9D8(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    T2GUIElement::SetDimensions(a_fWidth, a_fHeight);
}

inline void T2GUIElement::Unk7F2AC9C4(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    T2GUIElement::GetDimensions(a_rfWidth, a_rfHeight);
}

inline void T2GUIElement::Unk7F2AC218()
{
    Unlink();
}

inline void T2GUIElement::RemoveFromParent()
{
    Unk7F2AC218();
    m_pParent = TNULL;
}

inline void T2GUIElement::SetFlag(TUINT32 a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet == TTRUE)
        m_uiFlags |= a_uiFlag;
    else
        m_uiFlags &= ~a_uiFlag;
}

inline void T2GUIElement::SetColour(TUINT32 a_uiColour)
{
    m_iColour = a_uiColour;
}

inline void T2GUIElement::SetAttachment(TINT a_iAnchor, TINT a_iPivot)
{
    m_iAnchor = a_iAnchor;
    m_iPivot = a_iPivot;
}

inline void T2GUIElement::Show()
{
    m_uiFlags |= 1;
}

inline TBOOL T2GUIElement::IsVisible()
{
    if (ms_pfnIsVisible && !ms_pfnIsVisible(this))
        return TFALSE;
    return m_uiFlags & 1;
}

// The GUI elements with data after the vptr: the compiler puts the vptr at
// 0x48, so these members begin at 0x4C in the derived object.
class AGUIFaderView : public T2GUIElement {
public:
    TUINT8 m_aUnk4C[0x28]; // 0x4C..0x73
    TFLOAT m_fTargetAlpha;       // 0x74: walk-bar scale
    TUINT8 m_aUnk78[0x8];  // 0x78..0x7F
    TFLOAT m_fAlphaSpeed;       // 0x80: walk-bar scale
    TFLOAT m_fAlphaDelay;       // 0x84: walk-bar scale
    TUINT8 m_aUnk88[0xC]; // 0x88..0x93
    TINT m_iColourIndex;        // 0x94: colour index
};

// A GUI element with 9 more slots (0x58 bytes, in game/AGUIAnimatedPicture.cpp:
// constructor fn_7F038B90, vtable lbl_80049418), the base of the text box
// and of AGameState's rectangle. Its slots 11 to 14 do nothing here.
class AGUIMenuEntry : public T2GUIElement {
public:
    AGUIMenuEntry();
    virtual ~AGUIMenuEntry();

    virtual void Highlight();
    virtual void Unhighlight();
    // The text box's takes a time (fn_7F215A10).
    virtual void UpdateEntry(TFLOAT a_fUnk);
    // Tells what a_puiFlags holds: 2 if bit 0x20 is set, 1 for 0x10, else 0
    // (fn_7F038C18).
    virtual TINT HandleButtons(const TUINT32 *a_puiFlags);
    // Stores a_bEnabled at 0x54 (fn_7F038C5C); the text box also switches
    // its colour between 0x00FF00FF and the dimmer 0x007F00FF.
    virtual void SetEnabled(TBOOL a_bEnabled);
    // Return 0 and two constants of .rodata (lbl_800494C8, lbl_800494CC);
    // the menu entries return their size or margins. Inline: the original
    // writes them (and their 0.0f constants) after the vtable.
    virtual TINT HasText() { return 0; }
    virtual TFLOAT GetMarginTop() { return 0.0f; }
    virtual TFLOAT GetMarginBottom() { return 0.0f; }
    virtual void SetEntryWidth(TFLOAT a_fWidth) {}

    // Links the element into a_pOther's ring, after it.
    void LinkAfter(AGUIMenuEntry *a_pOther);

    AGUIMenuEntry *m_pNextEntry;  // 0x4C: the next in the ring (the element itself at first)
    AGUIMenuEntry *m_pPrevEntry;  // 0x50: the previous one
    TBOOL m_bEnabled;  // 0x54: TTRUE at first
};

// A picture (0x68 bytes, code in game/AGUIAnimatedPicture.cpp). Its destructor is
// renamed _._12AGUIBackdrop: AFrontEndSplashState has one as a member, and
// GCC can't destroy a member whose destructor has an __asm__ name.
class T2GUIPolygon;

class AGUIBackdrop : public T2GUIElement {
public:
    AGUIBackdrop();
    virtual ~AGUIBackdrop();

    void DestroyPictures();
    // Loads the texture library "data/matlibs/<a_szName>.ttl" into 0x4C
    // (with g_iUse16BitBackdrops set, which nothing does, "<name>16<ext>.ttl").
    void LoadLibrary(const TCHAR *a_szName);
    // a_szName is a texture name ("bkg_...").
    void SetTexture(const TCHAR *a_szName);

    TUINT32 m_uiTextureLibrary;         // 0x4C: the texture library
    union {
        TUINT8 m_aUnk50[0x18];
        T2GUIPolygon *m_apPictures[6]; // 0x50: the six pictures (SetTexture)
    };
};

// Kept in g_pT2GUI (as in AApplication.cpp): the root GUI element is at 0x4.
class A2GUIRenderer;
class T2GUI {
public:
    void *m_pUnk00;
    T2GUIElement *m_pRootElement; // 0x4
    void SetUnk00(A2GUIRenderer *a_pUnk) __asm__("fn_7F2BA828");
    A2GUIRenderer *GetUnk00() __asm__("fn_7F2BA830");
    // Push and pop the element's transform (fn_7F2BA8DC, fn_7F2BAA34): the
    // second and third are where the element sits in its parent and its own
    // centre.
    void PushTransform(const T2GUITransform &a_rTransform, const TVector2 &a_rAnchorPos, const TVector2 &a_rPivotPos)
        __asm__("fn_7F2BA8DC");
    void PopTransform() __asm__("fn_7F2BAA34");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F2BA838");
};
extern T2GUI *g_pT2GUI;

// Screen bounds in g_iGUIMarginTop/E0/E4/E8, used by the GUI's scroll helpers.
extern TINT g_iGUIMarginTop;
extern TINT g_iGUIMarginLeft;
extern TINT g_iGUIMarginRight;
extern TINT g_iGUIMarginBottom;

#endif
