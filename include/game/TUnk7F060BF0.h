#ifndef GAME_TUNK7F060BF0_H
#define GAME_TUNK7F060BF0_H

#include "toshi/T2DList.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

class TUnk7F2B45F4;

// One texture of a loaded graphics file (the base of TUnk7F060FA4Texture, 8
// bytes): the renderer's texture object. Its code is in
// src/game/Unk7F05EF50.cpp.
class TUnk7F060D94 {
public:
    TUnk7F060D94();
    ~TUnk7F060D94();

    // Frees the texture object.
    void Unk7F060F64();
    // Makes the texture from one 0x34-byte description of the file's
    // "Textures" symbol.
    TBOOL Unk7F060DD0(void *a_pDescription) __asm__("fn_7F060DD0");

    TINT m_iUnk00;              // 0x0
    TUnk7F2B45F4 *m_pTexture;   // 0x4
};

// A texture with its name (0x14 bytes): the 8-byte texture object held as
// a member, then its name. (The array destructor passes flag 2 to both.)
class TUnk7F060FA4Texture {
public:
    TUnk7F060D94 m_oUnk00; // 0x0
    TString8 m_oName;      // 0x8
};

// The textures of a file: a pointer into the array and their number.
struct TUnk7F060FA4Textures {
    TUnk7F060FA4Textures() : m_pData(TNULL), m_iCount(0) {}

    TUnk7F060FA4Texture *m_pData; // 0x0
    TINT m_iCount;                // 0x4

    void Init()
    {
        m_pData = TNULL;
        m_iCount = 0;
    }
    TINT Size() const { return m_iCount; }
};

// A graphics file the scene loader has read (0x1E0 bytes): a node of the
// loader's list, its name, its textures and its TRB.
class TUnk7F060FA4 : public T2DList<TUnk7F060FA4>::Node {
public:
    TUnk7F060FA4() __asm__("fn_7F060FA4");
    ~TUnk7F060FA4();

    void Unk7F061054() __asm__("fn_7F061054");
    TBOOL Unk7F061130(TTRB *a_pTRB);
    TBOOL Unk7F061178(void *a_pTextures) __asm__("fn_7F061178");
    TUnk7F060FA4Texture *Unk7F061300(TINT a_iIndex);
    TINT Unk7F061310(const TCHAR *a_szName) __asm__("fn_7F061310");

    TString8 m_oName;               // 0x8
    TUnk7F060FA4Texture *m_pBlock;  // 0x14: the array with its count in front
    TUnk7F060FA4Textures m_oTextures; // 0x18
    TTRB m_oTRB;                    // 0x20
};

// The scene loader (the object in lbl_801958B8): the list of graphics files
// at 4 (the 4 bytes before it are a singleton base).
class TUnk7F060BF0 {
public:
    TUnk7F060FA4 *Unk7F060BF0(TTRB *a_pTRB, const TCHAR *a_szName);
    TUnk7F060FA4Texture *Unk7F060C84(const TCHAR *a_szName, TUnk7F060FA4 **a_ppFile, TINT *a_piIndex) __asm__("fn_7F060C84");

    static TUnk7F060BF0 *ms_pSingleton __asm__("lbl_801958B8");
    // 0 or 1: the textures a file shares with an earlier one are skipped.
    static TINT ms_iUnk801958BC __asm__("lbl_801958BC");

    TINT m_iUnk00;                   // 0x0
    T2DList<TUnk7F060FA4> m_oFiles;  // 0x4
};

#endif
