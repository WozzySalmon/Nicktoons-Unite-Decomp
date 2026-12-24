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
// (Unk7F2AECAC). The four corners' texture coordinates are at 0x1C.
class T2GUITextureSection {
public:
    // OpenBarnyard's (without its Abs).
    T2GUIMaterial *GetMaterial() const { return m_pUnk18; }
    TFLOAT GetWidth() const { return m_iUnk10 - m_iUnk08; }
    TFLOAT GetHeight() const { return m_iUnk14 - m_iUnk0C; }

    const TCHAR *m_szName;        // 0x0
    const TCHAR *m_szTextureFile; // 0x4
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
    T2GUIMaterial *m_pUnk18;  // 0x18
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TFLOAT m_fUnk38;
};

#endif
