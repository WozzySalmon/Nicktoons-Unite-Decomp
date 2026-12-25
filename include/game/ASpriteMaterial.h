#ifndef GAME_ASPRITEMATERIAL_H
#define GAME_ASPRITEMATERIAL_H

#include "toshi/TMaterial.h"
#include "toshi/TTextureResource.h"

// The sprite material (0x54 bytes) from game/ASpriteShader.cpp, as in
// OpenToshi. TMaterial's slots are in toshi/TMaterial.h.
class ASpriteMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    ASpriteMaterial();
    virtual ~ASpriteMaterial();

    virtual void SetBlendMode(TINT a_eBlendMode);
    virtual void SetPrimitiveType(TINT a_ePrimitiveType);

    TUINT32 m_auiUnk48[1]; // 0x48, written by ASpriteMaterialHAL
    TINT m_ePrimitiveType; // 0x4C
    TINT m_eBlendMode;     // 0x50
};

#endif
