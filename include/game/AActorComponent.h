#ifndef GAME_AACTORCOMPONENT_H
#define GAME_AACTORCOMPONENT_H

#include "game/ANTEntityComponent.h"
#include "toshi/TVector4.h"

// An entity component that moves its entity towards a position over time and
// then asks a ground motor component in the entity's component list to apply
// the movement. 0x50 bytes. Its vtable adds two virtual functions to the
// ten of ANTEntityComponent; the ninth slot overrides the parent's Unk9.
class AActorComponent : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    AActorComponent();
    virtual ~AActorComponent();

    virtual void Unk9(TFLOAT a_fDeltaTime) __asm__("fn_7F0B6204");
    virtual void Unk11(TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TINT a_iUnk) __asm__("fn_7F0B6570");
    // Reads f1 and f2 only; ANTCharEntity's slot 5 passes two floats.
    virtual void Unk12(TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F0B659C");

    TINT m_iUnk18;       // 0x18
    TFLOAT m_fUnk1C;     // 0x1C
    TFLOAT m_fUnk20;     // 0x20
    TFLOAT m_fUnk24;     // 0x24
    TUINT8 m_aUnk28[8];  // 0x28
    TVector4 m_vUnk30;   // 0x30
    TINT m_iUnk40;       // 0x40
    TINT m_iUnk44;       // 0x44
    TUINT8 m_aUnk48[8];  // 0x48
};

#endif
