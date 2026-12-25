#ifndef GAME_ATEXTURE_H
#define GAME_ATEXTURE_H

#include "toshi/Defines.h"

class TTextureResourceHAL;

// One texture of a loaded graphics file (the base of AMaterialLibraryTexture, 8
// bytes): the renderer's texture object. Its code is in
// src/game/AModelManager.cpp.
class ATexture {
public:
    ATexture();
    ~ATexture();

    // Frees the texture object.
    void Destroy();
    // Makes the texture from one 0x34-byte description of the file's
    // "Textures" symbol.
    TBOOL Init(void *a_pDescription);

    TINT m_iUnk00;              // 0x0
    TTextureResourceHAL *m_pTexture;   // 0x4
};

#endif
