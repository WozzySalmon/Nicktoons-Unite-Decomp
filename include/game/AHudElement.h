#ifndef GAME_AHUDELEMENT_H
#define GAME_AHUDELEMENT_H

#include "toshi/TObject.h"
#include "toshi/TDList.h"

// Base class of the HUD's elements (ABarHudElement, ADialogHudElement,
// AFloatHudElement, ALetterBoxHudElement...), 0x18 bytes. It is also a node
// of a doubly linked list at 0x4: the constructor links the node to itself
// before it stores the vtable pointer, as a base class's constructor does.
// No Toshi decomp has the class, so the virtual functions keep their
// addresses' names. The code is in src/game/AHudElement.cpp.
class AHudElement : public TObject, public TGenericDList::TNode {
    TDECLARE_CLASS();

public:
    // The argument is a small number (2 in AFloatHudElement's constructor),
    // perhaps the element's type.
    AHudElement(TINT a_iUnk);
    virtual ~AHudElement();

    virtual void Unk7F015430() __asm__("fn_7F015430");
    virtual void Unk7F015434() __asm__("fn_7F015434");
    virtual TBOOL Unk7F015438() __asm__("fn_7F015438");
    virtual void Unk7F015440() __asm__("fn_7F015440");
    virtual TBOOL Unk7F01544C() __asm__("fn_7F01544C");
    virtual void Unk7F01545C() __asm__("fn_7F01545C");
    virtual void Unk7F015444() __asm__("fn_7F015444");
    virtual void Unk7F015448() __asm__("fn_7F015448");

    TINT m_iUnk0C;  // 0x0C: the constructor's argument
    TINT m_iUnk10;  // 0x10
    TBOOL m_bUnk14; // 0x14: set by Unk7F01544C, cleared by Unk7F01545C
};

// Inline, emitted after the static initialiser in this order (not the
// vtable's).
inline void AHudElement::Unk7F015430() {}
inline void AHudElement::Unk7F015434() {}
inline TBOOL AHudElement::Unk7F015438() { return TTRUE; }
inline void AHudElement::Unk7F015440() {}
inline void AHudElement::Unk7F015444() {}
inline void AHudElement::Unk7F015448() {}
inline TBOOL AHudElement::Unk7F01544C()
{
    m_bUnk14 = TTRUE;
    return TTRUE;
}
inline void AHudElement::Unk7F01545C() { m_bUnk14 = TFALSE; }

#endif
