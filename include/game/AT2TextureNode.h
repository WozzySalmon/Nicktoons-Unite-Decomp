#ifndef GAME_AT2TEXTURENODE_H
#define GAME_AT2TEXTURENODE_H

#include "toshi/T2DList.h"
#include "toshi/TString8.h"

class ATexture;
class TTextureResourceHAL;

// A texture record of ATextureLibraryManager's lists (0x20 bytes).
class TTextureEntry;

class AT2TextureNode : public T2GenericDList::Node {
public:
    AT2TextureNode() : m_pTexture(TNULL), m_iNumUsers(0), m_pTextureHAL(TNULL) {}

    // Sets the record up from a library entry.
    void SetUp(TTextureEntry *a_pEntry);
    // Lets the texture go and clears the name.
    void Release();

    ATexture *m_pTexture;  // 0x8
    TString8 m_oName;    // 0xC
    TINT m_iNumUsers;       // 0x18: the number of users
    TTextureResourceHAL *m_pTextureHAL; // 0x1C: m_pTexture's texture object
};

#endif
