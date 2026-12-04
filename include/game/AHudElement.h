#ifndef GAME_AHUDELEMENT_H
#define GAME_AHUDELEMENT_H

#include "toshi/TObject.h"
#include "toshi/T2DList.h"

// Base class of the HUD's elements (ABarHudElement, ADialogHudElement,
// AFloatHudElement, ALetterBoxHudElement...), 0x18 bytes, as in
// OpenBarnyard's HUD/AHudElement.h. It is also a node of AHudManager's list
// at 0x4 (OpenBarnyard's T2DList<AHudElement>::Node): the constructor links
// the node to itself before it stores the vtable pointer, as a base class's
// constructor does. Unlike OpenBarnyard's, an element starts hidden, Show
// returns TTRUE and there is no m_bOwnedByManager. The virtual functions
// keep their addresses' names (only Show, Hide and OnAttach do something,
// so the parameters are OpenBarnyard's). The code is in
// src/game/AHudElement.cpp.
class AHudElement : public TObject, public T2GenericDList::Node {
    TDECLARE_CLASS();

public:
    // An element is shown while its mask shares a bit with the HUD mask
    // (AHudManager tests it with `and.`; callers pass 0x2, 0x10, 0x20...).
    typedef TUINT32 Mask;

    AHudElement(Mask a_eMask);
    virtual ~AHudElement();

    // ADialogHudElement's moves its dialog widget there (TGUIWidget::SetPosition).
    virtual void Unknown1(TINT a_iX, TINT a_iY) __asm__("fn_7F015430");
    virtual void GetDimensions(TINT &a_rWidth, TINT &a_rHeight) __asm__("fn_7F015434");
    virtual TBOOL OnAttach() __asm__("fn_7F015438");
    virtual void OnDetach() __asm__("fn_7F015440");
    virtual TBOOL Show() __asm__("fn_7F01544C");
    virtual void Hide() __asm__("fn_7F01545C");
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F015444");
    virtual void Reset() __asm__("fn_7F015448");

    Mask m_eMask;              // 0x0C
    TBOOL m_bForceHide;        // 0x10
    TBOOL m_bCurrentlyVisible; // 0x14
};

// Inline, emitted after the static initialiser in the order of these
// definitions (not the vtable's).
inline void AHudElement::Unknown1(TINT a_iX, TINT a_iY) {}
inline void AHudElement::GetDimensions(TINT &a_rWidth, TINT &a_rHeight) {}
inline TBOOL AHudElement::OnAttach() { return TTRUE; }
inline void AHudElement::OnDetach() {}
inline void AHudElement::Update(TFLOAT a_fDeltaTime) {}
inline void AHudElement::Reset() {}
inline TBOOL AHudElement::Show()
{
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}
inline void AHudElement::Hide() { m_bCurrentlyVisible = TFALSE; }

#endif
