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
    virtual void SetEnabled(TINT a_iUnk); // slot 4
    virtual void Unk5(); // slot 5
    virtual void Unk6(); // slot 6
    // Slot 7: the owner became visible (TTRUE) or hidden (ANTWorldEntity's
    // slot 19).
    virtual void OnVisibilityChanged(TBOOL a_bVisible); // slot 7
    virtual void ResetComponent(); // slot 8
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 9
    // fn_7F0F7988 passes the owner as r4 to this slot.
    virtual void SetOwner(void *a_pUnk); // slot 10


    T2GenericSList::Node *GetListNode() TSTRIPPED; // the list node is at +4

    // Set by the constructor.
    TFLOAT m_fTickInterval; // 0x08: 1/60
    // 0x0C: TNULL at first. An object whose vtable pointer is at 0x14
    // (AGndMotorComponent calls its virtual functions), perhaps the entity
    // that owns the component.
    void *m_pOwner;
    TINT m_iEnabled;   // 0x10: 1, set by SetEnabled
    TFLOAT m_fTimeSinceTick; // 0x14: 0
};

// The inline virtual functions, defined outside the class so that they can
// keep their address names. They are emitted once, with the vtable, in the
// unit that defines GetClass (src/game/ANTEntityComponent.cpp); derived
// classes' vtables point there.
inline void ANTEntityComponent::SetEnabled(TINT a_iUnk) { m_iEnabled = a_iUnk; }
inline void ANTEntityComponent::Unk5() {}
inline void ANTEntityComponent::Unk6() {}
inline void ANTEntityComponent::OnVisibilityChanged(TBOOL a_bVisible) {}
inline void ANTEntityComponent::ResetComponent() {}
inline void ANTEntityComponent::Tick(TFLOAT a_fDeltaTime) {}
inline void ANTEntityComponent::SetOwner(void *a_pUnk) {}
inline T2GenericSList::Node *ANTEntityComponent::GetListNode() { return this; }

#endif
