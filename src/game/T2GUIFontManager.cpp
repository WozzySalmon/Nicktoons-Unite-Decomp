// Unit 0x7F2ADC30-0x7F2AE338: T2GUIFontManager (include/game/T2GUIFontManager.h).
#include <new>
#include "game/AVibratorManager.h"
#include "game/T2GUIElement.h"
#include "toshi/T2GUITransform.h"
#include "toshi/TVector2.h"
#include "toshi/TMemory.h"
#include "game/T2GUIFont.h"
#include "game/T2GUIFontManager.h"
#include "toshi/TGUIFont.h"
#include <string.h>
#include "toshi/TStringManager.h"
#include "game/T2GUIRenderer.h"

// ---- The font manager ----

extern "C" {
// Called by AApplication::OnCreate and when it ends.
TBOOL fn_7F2ADC30(void)
{
    return TTRUE;
}

void fn_7F2ADC38(void)
{
}
}

T2GUIFontResource T2GUIFontManager::s_fontresources[1];
T2GUIFontRef T2GUIFontManager::s_fontrefs[16];

TBOOL T2GUIFontManager::Open(const TCHAR *a_szFileName)
{
    T2GUIFontResource *pResource = FindFontResource(a_szFileName);
    if (pResource) {
        pResource->m_iRefCount++;
        return TTRUE;
    }
    pResource = FindUnusedFontResource();
    if (pResource == TNULL)
        return TFALSE;
    if (pResource->m_oTRB.Load(a_szFileName, 0) == TTRB::ERROR_OK) {
        pResource->m_szFileName = new TCHAR[strlen(a_szFileName) + 1];
        memcpy(pResource->m_szFileName, a_szFileName, strlen(a_szFileName) + 1);
        pResource->m_iRefCount++;
        CreateFontFromResource(pResource);
        return TTRUE;
    }
    return TFALSE;
}

void T2GUIFontManager::Close(const TCHAR *a_szFileName)
{
    T2GUIFontResource *pResource = FindFontResource(a_szFileName);
    if (pResource) {
        if (--pResource->m_iRefCount == 0) {
            DestroyFontRefs(pResource);
            pResource->m_oTRB.Close();
            TFree(pResource->m_szFileName);
        }
    }
}

T2GUIFont *T2GUIFontManager::FindFont(const TCHAR *a_szFontName)
{
    T2GUIFontRef *pRef = FindFontRef(a_szFontName);
    if (pRef) {
        pRef->m_iNumRefs++;
        return pRef->m_pFont;
    }
    return TNULL;
}

void T2GUIFontManager::ReleaseFont(T2GUIFont *a_pFont)
{
    if (a_pFont) {
        T2GUIFontRef *pRef = FindFontRefOfFont(a_pFont);
        pRef->m_iNumRefs--;
    }
}

TGUIFont *T2GUIFontManager::FindGUIFont(const TCHAR *a_szFontName)
{
    T2GUIFontRef *pRef = FindFontRef(a_szFontName);
    if (pRef) {
        if (pRef->m_pGUIFont == TNULL) {
            pRef->m_pGUIFont = new TGUIFont();
            pRef->m_pGUIFont->CopyFrom(*(const TGUIFont *)pRef->m_pFont);
        }
        return pRef->m_pGUIFont;
    }
    return TNULL;
}

void T2GUIFontManager::DestroyGUIFonts()
{
    for (TINT i = 0; i < 16; i++) {
        if (s_fontrefs[i].m_pGUIFont)
            delete s_fontrefs[i].m_pGUIFont;
        s_fontrefs[i].m_pGUIFont = TNULL;
    }
}

T2GUIFontResource *T2GUIFontManager::FindFontResource(const TCHAR *a_szFileName)
{
    for (TINT i = 0; i < 1; i++) {
        if (s_fontresources[i].m_iRefCount > 0 && stricmp(a_szFileName, s_fontresources[i].m_szFileName) == 0)
            return &s_fontresources[i];
    }
    return TNULL;
}

T2GUIFontResource *T2GUIFontManager::FindUnusedFontResource()
{
    for (TINT i = 0; i < 1; i++) {
        if (s_fontresources[i].m_iRefCount == 0)
            return &s_fontresources[i];
    }
    return TNULL;
}

T2GUIFontRef *T2GUIFontManager::FindFontRefOfFont(T2GUIFont *a_pFont)
{
    for (TINT i = 0; i < 16; i++) {
        if (s_fontrefs[i].m_pResource != TNULL && s_fontrefs[i].m_pFont == a_pFont)
            return &s_fontrefs[i];
    }
    return TNULL;
}

T2GUIFontRef *T2GUIFontManager::FindFontRef(const TCHAR *a_szFontName)
{
    for (TINT i = 0; i < 16; i++) {
        if (s_fontrefs[i].m_pResource != TNULL && stricmp(a_szFontName, s_fontrefs[i].m_szName) == 0)
            return &s_fontrefs[i];
    }
    return TNULL;
}

T2GUIFontRef *T2GUIFontManager::FindUnusedFontRef()
{
    for (TINT i = 0; i < 16; i++) {
        if (s_fontrefs[i].m_pResource == TNULL)
            return &s_fontrefs[i];
    }
    return TNULL;
}

void T2GUIFontManager::CreateFontFromResource(T2GUIFontResource *a_pResource)
{
    TTRB *pTRB = &a_pResource->m_oTRB;
    TINT iSymbol = 0;
    TTRB::TTRBSymbol *pSymbol;
    while ((pSymbol = pTRB->GetSymbol(iSymbol++)) != TNULL) {
        const TCHAR *szName = pTRB->GetSymbolName(pSymbol);
        T2GUIFontRef *pRef = FindFontRef(szName);
        if (pRef == TNULL) {
            pRef = FindUnusedFontRef();
            if (pRef == TNULL)
                return;
            pRef->m_szName = new TCHAR[strlen(szName) + 1];
            memcpy(pRef->m_szName, szName, strlen(szName) + 1);
            pRef->m_pFont = new T2GUIFont();
            pRef->m_pFont->Create((T2GUIFontDef *)pTRB->GetSymbolAddress(pRef->m_szName));
            pRef->m_pResource = a_pResource;
            pRef->m_pGUIFont = TNULL;
        }
    }
}

TBOOL T2GUIFontManager::DestroyFontRefs(T2GUIFontResource *a_pResource)
{
    for (TINT i = 0; i < 16; i++) {
        if (s_fontrefs[i].m_pResource == a_pResource) {
            if (s_fontrefs[i].m_pGUIFont) {
                delete s_fontrefs[i].m_pGUIFont;
                s_fontrefs[i].m_pGUIFont = TNULL;
            }
            if (s_fontrefs[i].m_iNumRefs > 0)
                s_fontrefs[i].m_iNumRefs = 0;
            TFree(s_fontrefs[i].m_szName);
            if (s_fontrefs[i].m_pFont)
                delete s_fontrefs[i].m_pFont;
            s_fontrefs[i].m_pResource = TNULL;
        }
    }
    return TTRUE;
}
