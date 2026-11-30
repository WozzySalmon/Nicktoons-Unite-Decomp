#ifndef GAME_TUNK7F059C10_H
#define GAME_TUNK7F059C10_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class AModelInstance;
class TMatrix44;

// The 0x10-byte record at TUnk7F059C10+0x8. Its four words are copied into
// the stack vector in ANTWorldEntityStaticMesh's slot 20.
class TUnk7F086FF4 {
public:
    TVector4 m_vUnk00; // 0x00
};

// The 0x30-byte object at ANTWorldEntityStaticMesh's 0xD0. Its constructor
// (fn_7F059C10) takes the two owner vectors the mesh passes it and zeroes
// the pointer at 0x2C. Only the members this unit reads are named, from
// their offsets; the code is in game/Unk7F055728.cpp (not decompiled).
class TUnk7F059C10 {
public:
    TUnk7F059C10(void *a_pUnk4, void *a_pUnk8) __asm__("fn_7F059C10");
    // The two setters APropGlowStatic calls on the object at 0xD0.
    void Unk7F059D54(TFLOAT a_fValue) __asm__("fn_7F059D54");
    void Unk7F059D94(TFLOAT a_fValue) __asm__("fn_7F059D94");
    void Unk7F059C54(TINT a_iBone, TMatrix44 &a_rOut) __asm__("fn_7F059C54");

    // APickupSolid checks the pointer at 0x2C three times before writing
    // m_fUnk28; the original calls this inline helper on each occasion.
    TBOOL Unk2C() const
    {
        TBOOL bFlag = TTRUE;
        if (m_pUnk2C == TNULL)
            bFlag = TFALSE;
        return bFlag;
    }

    void *m_pUnk0;         // 0x00: the object itself (set by fn_7F059C10)
    void *m_pUnk4;         // 0x04: the entity's rotation
    TUnk7F086FF4 *m_pUnk8; // 0x08: the entity's translation as a vector record
    TUINT8 m_aUnk0C[0x4];  // 0x0C
    TVector4 m_vUnk10;     // 0x10 (0xE0 in the entity): the shrink colour
    TINT m_iUnk20;         // 0x20 (0xF0 in the entity)
    TINT m_iUnk24;         // 0x24 (0xF4 in the entity): the static mesh's visibility state
    TFLOAT m_fUnk28;       // 0x28 (0xF8 in the entity)
    AModelInstance *m_pUnk2C; // 0x2C: the model instance
};

#endif
