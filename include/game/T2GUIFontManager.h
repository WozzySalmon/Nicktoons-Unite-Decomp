#ifndef GAME_T2GUIFONTMANAGER_H
#define GAME_T2GUIFONTMANAGER_H

#include "game/T2GUIFont.h"
#include "toshi/TTRB.h"

class TUnk7F26245C;

// A loaded font file (0x1C8 bytes; OpenBarnyard's T2GUIFontResource).
struct T2GUIFontResource {
    T2GUIFontResource() : m_szFileName(TNULL) { m_iRefCount = 0; }

    TCHAR *m_szFileName; // 0x0
    TTRB m_oTRB;         // 0x4
    TINT m_iRefCount;    // 0x1C4
};

// A font of a font file by name (0x14 bytes; OpenBarnyard's T2GUIFontRef).
struct T2GUIFontRef {
    T2GUIFontRef()
    {
        m_szName = TNULL;
        m_pFont = TNULL;
        m_pUnk1 = TNULL;
        m_pResource = TNULL;
        m_iNumRefs = 0;
    }

    TCHAR *m_szName;                // 0x0
    T2GUIFont *m_pFont;             // 0x4
    TUnk7F26245C *m_pUnk1;          // 0x8
    T2GUIFontResource *m_pResource; // 0xC
    TINT m_iNumRefs;                // 0x10
};

// The fonts of the GUI (OpenBarnyard's T2GUIFontManager): one font file at a
// time, up to 16 fonts. Code in game/T2GUIFontManager.cpp.
class T2GUIFontManager {
public:
    static TBOOL Open(const TCHAR *a_szFileName);
    static void Close(const TCHAR *a_szFileName);
    static T2GUIFont *FindFont(const TCHAR *a_szFontName);
    static void ReleaseFont(T2GUIFont *a_pFont);
    static T2GUIFontRef *FindFontRef(const TCHAR *a_szFontName);
    static T2GUIFontResource *FindFontResource(const TCHAR *a_szFileName);
    static TUnk7F26245C *FindFontUnk(const TCHAR *a_szFontName);

    static void DestroyFontUnks();
    static T2GUIFontRef *FindFontRefOfFont(T2GUIFont *a_pFont);
    static T2GUIFontRef *FindUnusedFontRef();
    static T2GUIFontResource *FindUnusedFontResource();
    static void CreateFontFromResource(T2GUIFontResource *a_pResource);
    static TBOOL DestroyFontRefs(T2GUIFontResource *a_pResource);

    static T2GUIFontResource s_fontresources[1] __asm__("lbl_80133530");
    static T2GUIFontRef s_fontrefs[16] __asm__("lbl_801336F8");
};

#endif
