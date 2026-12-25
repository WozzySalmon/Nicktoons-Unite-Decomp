#ifndef GAME_ASHIELDCALAMITOUSVLAD_H
#define GAME_ASHIELDCALAMITOUSVLAD_H

#include "game/ACalamitous.h"
#include "game/AShieldVlad.h"
#include "game/AShieldEffect.h"

// AShieldCalamitousVlad (0x1B0 bytes), a shield whose effect colours are
// offset by the vector at 0x1A0. Its unit is game/AShieldCalamitousVlad.cpp; its main
// vtable is _vt.21AShieldCalamitousVlad and its TObject vtable
// _vt.21AShieldCalamitousVlad.7TObject. The six overridden slots are the differences from
// AShieldVlad's _vt.11AShieldVlad.
class AShieldCalamitousVlad : public AShieldVlad {
    TDECLARE_CLASS();

public:
    AShieldCalamitousVlad(TINT a_iUnk, const TVector4 &a_rcVec);
    virtual ~AShieldCalamitousVlad(); // slot 1: AShieldCalamitousVlad::~AShieldCalamitousVlad (renamed _._21AShieldCalamitousVlad)

    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcVec); // slot 14
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33

    // Stand-ins for functions the original's linker removed: their constants
    // stayed in .rodata between the constructor's 1.0f and the vtable.
    TSTRIPPED TFLOAT UnkStrippedMinusOne();
    TSTRIPPED TFLOAT UnkStrippedZero();

    TVector4 m_vecOffset; // 0x1A0
};

#endif
