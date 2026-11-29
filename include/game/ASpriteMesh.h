#ifndef GAME_ASPRITEMESH_H
#define GAME_ASPRITEMESH_H

#include "toshi/TMesh.h"

// Placeholder for the sprite mesh (0x20 bytes) from game/Unk7F04A5A8.cpp.
// The virtual slots are TMesh's plus Create, Lock and Unlock (OpenToshi's
// ASpriteMesh); this unit only calls Create and inherits the other two.
class ASpriteMesh : public TMesh {
    TDECLARE_CLASS();

public:
    ASpriteMesh() __asm__("fn_7F04BC44");
    virtual ~ASpriteMesh();

    // ASpriteMesh's own overrides; the linker fills these slots from
    // game/Unk7F04A5A8.cpp (the original's vtable proves they are there).
    virtual TBOOL Validate() __asm__("fn_7F04BCD4");
    virtual void Invalidate() __asm__("fn_7F04BD74");

    virtual TBOOL Create(TUINT32 a_uiFlags) = 0;
    virtual TBOOL Lock(void *a_pLockBuffer) __asm__("fn_7F04BD8C");
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices) __asm__("fn_7F04BD94");

    TUINT32 m_iUnk10;    // 0x10
    TUINT8 m_aUnk14[0xC]; // 0x14
};

#endif
