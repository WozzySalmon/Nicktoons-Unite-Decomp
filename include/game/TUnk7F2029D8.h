#ifndef GAME_TUNK7F2029D8_H
#define GAME_TUNK7F2029D8_H

#include "game/TUnkGUIElement.h"

class TUnk7F2AE338;

// The plasma background (0x64 bytes, game/Unk7F202744.cpp): a material
// library and three of its materials, a gradient and two clouds (one
// drifting round, one scrolling).
class TUnk7F2029D8 : public TUnkGUIElement {
public:
    TUnk7F2029D8(const TCHAR *a_szMatLib, const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive) __asm__("fn_7F2029D8");
    virtual ~TUnk7F2029D8();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F202AC0");

    // Makes the three pictures.
    void Init(const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive) __asm__("fn_7F202B1C");
    // Deletes the pictures.
    void Clear() __asm__("fn_7F202CD4");
    // Moves picture a_iIndex (0 gradient, 1 turning cloud, 2 scrolling cloud).
    void UpdatePicture(TINT a_iIndex, TFLOAT a_fDeltaTime) __asm__("fn_7F202D54");
    void Unk7F202FE0(TFLOAT a_fAlpha) __asm__("fn_7F202FE0");
    TFLOAT Unk7F20303C(TINT a_iIndex) __asm__("fn_7F20303C");

    TUnk7F2AE338 *m_apPicture[3]; // 0x4C
    TFLOAT m_fUnk58;              // 0x58: the turning cloud's angle
    TFLOAT m_fUnk5C;              // 0x5C: the scrolling cloud's offset
    TINT m_iUnk60;                // 0x60: the material library
};

#endif
