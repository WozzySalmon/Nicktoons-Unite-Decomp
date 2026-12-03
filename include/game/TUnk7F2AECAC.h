#ifndef GAME_TUNK7F2AECAC_H
#define GAME_TUNK7F2AECAC_H

#include "toshi/Defines.h"
#include "game/TUnkGUIElement.h"

// A record of the texture table (OpenBarnyard's T2GUITextureSection, 0x3C
// bytes): the objects returned by T2GUITextureSectionManager::GetTextureSection
// (Unk7F2AECAC). The four corners' texture coordinates are at 0x1C.
class TUnk7F2AECAC {
public:
    const TCHAR *m_szName;        // 0x0
    const TCHAR *m_szTextureFile; // 0x4
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TUnkGUIElement *m_pUnk18; // 0x18: GUI element with its vtable at 0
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
