#ifndef GAME_ANTENTITYCOMPONENT_H
#define GAME_ANTENTITYCOMPONENT_H

#include "toshi/TObject.h"

// Base class of the entity components (AMotorComponent, ANavigatingComponent,
// AGndMotorComponent...). 0x18 bytes. Its code is in the unit at 0x7F0BB31C,
// not decompiled yet: the functions keep their address names.
class ANTEntityComponent : public TObject {
    TDECLARE_CLASS();

public:
    ANTEntityComponent() __asm__("fn_7F0BB340");
    virtual ~ANTEntityComponent() {}
    virtual void SetUnk10(TINT a_iUnk) __asm__("fn_7F0BB474");
    virtual void Unk5() __asm__("fn_7F0BB47C");
    virtual void Unk6() __asm__("fn_7F0BB480");
    virtual void Unk7() __asm__("fn_7F0BB484");
    virtual void Unk8() __asm__("fn_7F0BB488");
    virtual void Unk9() __asm__("fn_7F0BB48C");
    virtual void Unk10() __asm__("fn_7F0BB490");

    // Set by the constructor (fn_7F0BB340).
    void *m_pUnk04;  // 0x04: its own address
    TFLOAT m_fUnk08; // 0x08: 1/60
    TINT m_iUnk0C;   // 0x0C: 0
    TINT m_iUnk10;   // 0x10: 1, set by SetUnk10
    TFLOAT m_fUnk14; // 0x14: 0
};

// The inline virtual functions, defined outside the class so that they can
// keep their address names. They are emitted once, with the vtable, in the
// unit that defines GetClass (0x7F0BB31C); derived classes' vtables point there.
inline void ANTEntityComponent::SetUnk10(TINT a_iUnk) { m_iUnk10 = a_iUnk; }
inline void ANTEntityComponent::Unk5() {}
inline void ANTEntityComponent::Unk6() {}
inline void ANTEntityComponent::Unk7() {}
inline void ANTEntityComponent::Unk8() {}
inline void ANTEntityComponent::Unk9() {}
inline void ANTEntityComponent::Unk10() {}

#endif
