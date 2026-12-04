#ifndef GAME_ANTENTITYCOMPONENT_H
#define GAME_ANTENTITYCOMPONENT_H

#include "toshi/TObject.h"
#include "toshi/T2SList.h"

// Base class of the entity components (AMotorComponent, ANavigatingComponent,
// AGndMotorComponent...). 0x18 bytes. It is also a node of a singly linked
// list at 0x4 (its constructor sets the node's pointer to the node before
// the vtable pointer, as a base class's constructor does; OpenBarnyard's
// classes in such lists derive from T2SList<T>::Node). The code is in
// src/game/ANTEntityComponent.cpp; the virtual functions' names are unknown.
class ANTEntityComponent : public TObject, public T2GenericSList::Node {
    TDECLARE_CLASS();

public:
    ANTEntityComponent();
    virtual ~ANTEntityComponent() {}
    virtual void SetUnk10(TINT a_iUnk) __asm__("fn_7F0BB474"); // slot 4
    virtual void Unk5() __asm__("fn_7F0BB47C"); // slot 5
    virtual void Unk6() __asm__("fn_7F0BB480"); // slot 6
    // Slot 7: the owner became visible (TTRUE) or hidden (ANTWorldEntity's
    // slot 19).
    virtual void Unk7(TBOOL a_bVisible) __asm__("fn_7F0BB484"); // slot 7
    virtual void Unk8() __asm__("fn_7F0BB488"); // slot 8
    virtual void Unk9(TFLOAT a_fDeltaTime) __asm__("fn_7F0BB48C"); // slot 9
    // fn_7F0F7988 passes the owner as r4 to this slot.
    virtual void Unk10(void *a_pUnk) __asm__("fn_7F0BB490"); // slot 10


    T2GenericSList::Node *GetListNode() TSTRIPPED; // the list node is at +4

    // Set by the constructor.
    TFLOAT m_fUnk08; // 0x08: 1/60
    // 0x0C: TNULL at first. An object whose vtable pointer is at 0x14
    // (AGndMotorComponent calls its virtual functions), perhaps the entity
    // that owns the component.
    void *m_pUnk0C;
    TINT m_iUnk10;   // 0x10: 1, set by SetUnk10
    TFLOAT m_fUnk14; // 0x14: 0
};

// The inline virtual functions, defined outside the class so that they can
// keep their address names. They are emitted once, with the vtable, in the
// unit that defines GetClass (src/game/ANTEntityComponent.cpp); derived
// classes' vtables point there.
inline void ANTEntityComponent::SetUnk10(TINT a_iUnk) { m_iUnk10 = a_iUnk; }
inline void ANTEntityComponent::Unk5() {}
inline void ANTEntityComponent::Unk6() {}
inline void ANTEntityComponent::Unk7(TBOOL a_bVisible) {}
inline void ANTEntityComponent::Unk8() {}
inline void ANTEntityComponent::Unk9(TFLOAT a_fDeltaTime) {}
inline void ANTEntityComponent::Unk10(void *a_pUnk) {}
inline T2GenericSList::Node *ANTEntityComponent::GetListNode() { return this; }

#endif
