#ifndef GAME_ASPRITEMATERIAL_H
#define GAME_ASPRITEMATERIAL_H

#include "toshi/TMaterial.h"

// Placeholder for the sprite material (0x54 bytes) from
// game/Unk7F04A5A8.cpp. TMaterial's slots are in toshi/TMaterial.h; OpenToshi
// gives the names of the two extra ones.
class ASpriteMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    ASpriteMaterial() __asm__("fn_7F04BBBC");
    virtual ~ASpriteMaterial();

    virtual TINT SetBlendMode(TINT a_eBlendMode) __asm__("fn_7F04BC34");
    virtual TINT SetPrimitiveType(TINT a_ePrimitiveType) __asm__("fn_7F04BC3C");

    TUINT32 m_auiUnk48[1]; // 0x48
    TUINT8 m_aUnk4C[8];  // 0x4C
};

#endif
