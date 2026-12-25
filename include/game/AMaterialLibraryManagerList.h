#ifndef GAME_AMATERIALLIBRARYMANAGERLIST_H
#define GAME_AMATERIALLIBRARYMANAGERLIST_H

#include "toshi/T2DList.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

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

// A texture with its name (0x14 bytes): the 8-byte texture object held as
// a member, then its name. (The array destructor passes flag 2 to both.)
class AMaterialLibraryTexture {
public:
    ATexture m_oTexture; // 0x0
    TString8 m_oName;      // 0x8
};

// The textures of a file: a pointer into the array and their number.
struct AMaterialLibraryTextures {
    AMaterialLibraryTextures() : m_pData(TNULL), m_iCount(0) {}

    AMaterialLibraryTexture *m_pData; // 0x0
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
class AMaterialLibrary : public T2DList<AMaterialLibrary>::Node {
public:
    AMaterialLibrary();
    ~AMaterialLibrary();

    void Clear();
    TBOOL Load(TTRB *a_pTRB);
    TBOOL CreateTextures(void *a_pTextures);
    AMaterialLibraryTexture *GetTextureAt(TINT a_iIndex);
    TINT FindTextureIndex(const TCHAR *a_szName);

    TString8 m_oName;               // 0x8
    AMaterialLibraryTexture *m_pBlock;  // 0x14: the array with its count in front
    AMaterialLibraryTextures m_oTextures; // 0x18
    TTRB m_oTRB;                    // 0x20
};

// The scene loader (the object in AMaterialLibraryManagerList::ms_pSingleton): the list of graphics
// files at 4 (the 4 bytes before it are a singleton base).
class AMaterialLibraryManagerList {
public:
    AMaterialLibrary *LoadTextures(TTRB *a_pTRB, const TCHAR *a_szName);
    AMaterialLibraryTexture *FindTexture(const TCHAR *a_szName, AMaterialLibrary **a_ppFile, TINT *a_piIndex);

    static AMaterialLibraryManagerList *ms_pSingleton __asm__("_27AMaterialLibraryManagerList.ms_pSingleton");
    // 0 or 1: the textures a file shares with an earlier one are skipped.
    static TINT ms_iTextureNameCheck __asm__("_27AMaterialLibraryManagerList.ms_iTextureNameCheck");

    TINT m_iUnk00;                   // 0x0
    T2DList<AMaterialLibrary> m_oFiles;  // 0x4
};

#endif
