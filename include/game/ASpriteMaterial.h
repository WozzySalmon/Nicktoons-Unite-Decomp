#ifndef GAME_ASPRITEMATERIAL_H
#define GAME_ASPRITEMATERIAL_H

#include "toshi/TMaterial.h"
#include "toshi/TTextureResource.h"

// The sprite material (0x54 bytes) from game/ASpriteShader.cpp, as in
// OpenToshi. TMaterial's slots are in toshi/TMaterial.h.
class ASpriteMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    // m_eBlendMode: the numbers of AParticleManager::GetBlendMode, and 6, which puts the
    // colour on the screen unmixed
    enum {
        BLENDMODE_DEFAULT = 0,
        BLENDMODE_TRANSLUCENT,
        BLENDMODE_ADDITIVE = 3,
        BLENDMODE_OPAQUE = 6
    };

    ASpriteMaterial();
    virtual ~ASpriteMaterial();

    virtual void SetBlendMode(TINT a_eBlendMode);
    virtual void SetPrimitiveType(TINT a_ePrimitiveType);

    TUINT32 m_auiUnk48[1]; // 0x48, written by ASpriteMaterialHAL
    TINT m_ePrimitiveType; // 0x4C
    TINT m_eBlendMode;     // 0x50
};

#endif
