#ifndef GAME_TUNK7F2029D8_H
#define GAME_TUNK7F2029D8_H

#include "game/TUnkGUIElement.h"

// The plasma background (0x64 bytes, game/Unk7F202744.cpp): a material
// library and three of its materials. Only its constructor is used here.
class TUnk7F2029D8 : public TUnkGUIElement {
public:
    TUnk7F2029D8(const TCHAR *a_szMatLib, const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive) __asm__("fn_7F2029D8");

    TUINT8 m_aUnk4C[0x64 - 0x4C];
};

#endif
