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

// The texture at a sprite material's m_pTextures[0] is a TTextureResource
// subclass with its dimensions at 0x98 and 0x9A (AGUITextureFactory's
// Validate reads them). Its class name is not known.
class ASpriteTexture : public TTextureResource {
public:
    TUINT8 m_aUnk38[0x38]; // 0x38
    TINT m_iFormat;         // 0x70: texture format
    TINT m_iTextureFlags;         // 0x74: texture flags
    TUINT8 m_aUnk78[0x20]; // 0x78
    TUINT16 m_iWidth;      // 0x98
    TUINT16 m_iHeight;     // 0x9A

};

#endif
