#ifndef GAME_ACRYSTAL_H
#define GAME_ACRYSTAL_H

#include "game/ANTWorldEntityStaticMesh.h"
#include "game/TUnk7F1E4F50.h"

// A crystal (0x190 bytes). Its unit, game/Unk7F1F9CB0.cpp, is not
// decompiled yet. The declarations are the three slots of its vtable
// (lbl_800A0EE8) that differ from ANTWorldEntityStaticMesh's: an inline
// destructor, an override of slot 11 and the new slot 72. The two keyframed
// values are initialised by its constructor and advanced by its update.
class ACrystal : public ANTWorldEntityStaticMesh {
    TDECLARE_CLASS();

public:
    ACrystal() __asm__("fn_7F1F9F60");
    ACrystal(TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F1F9FD0");
    virtual ~ACrystal() {}

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F1FA188"); // slot 11
    virtual void Unk7F1FA050() __asm__("fn_7F1FA050");                   // slot 72

    void Unk7F1FA0E4() __asm__("fn_7F1FA0E4");

    TUnk7F1E4F50 m_oUnk100; // 0x100
    TUnk7F1E4F50 m_oUnk144; // 0x144
    TINT m_iUnk188;         // 0x188: whether the crystal is active
    TUINT8 m_aUnk18C[0x4];  // 0x18C
};

#endif
