#ifndef GAME_T2GUITEXTURESECTION_H
#define GAME_T2GUITEXTURESECTION_H

#include "toshi/Defines.h"
#include "game/T2GUIElement.h"

// The renderer's material of a texture (what CreateMaterial makes). Only the
// slot the GUI code calls is known: it sets the way the texture is blended
// (the loading screen passes 0, 3 or 6).
class T2GUIMaterial {
public:
    virtual ~T2GUIMaterial() = 0;
    virtual void Unk1() = 0;
    virtual void Unk2() = 0;
    virtual void Unk3() = 0;
    virtual void Unk4() = 0;
    virtual void Unk5() = 0;
    virtual void Unk6() = 0;
    virtual void Unk7(TINT a_iUnk) = 0;
};

// A record of the texture table (OpenBarnyard's T2GUITextureSection, 0x3C
// bytes): the objects returned by T2GUITextureSectionManager::GetTextureSection
// (T2GUITextureSectionManager_GetTextureSection). The four corners' texture coordinates are at 0x1C.
class T2GUITextureSection {
public:
    // OpenBarnyard's (without its Abs).
    T2GUIMaterial *GetMaterial() const { return m_pMaterial; }
    TFLOAT GetWidth() const { return m_iRight - m_iLeft; }
    TFLOAT GetHeight() const { return m_iBottom - m_iTop; }

    const TCHAR *m_szName;        // 0x0
    const TCHAR *m_szTextureFile; // 0x4
    TINT m_iLeft;
    TINT m_iTop;
    TINT m_iRight;
    TINT m_iBottom;
    T2GUIMaterial *m_pMaterial;  // 0x18
    TFLOAT m_fU0;
    TFLOAT m_fV0;
    TFLOAT m_fU1;
    TFLOAT m_fV1;
    TFLOAT m_fU2;
    TFLOAT m_fV2;
    TFLOAT m_fU3;
    TFLOAT m_fV3;
};

#endif
