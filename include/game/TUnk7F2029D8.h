#ifndef GAME_TUNK7F2029D8_H
#define GAME_TUNK7F2029D8_H

#include "game/T2GUIElement.h"

class T2GUIPolygon;

// The plasma background (0x64 bytes, game/TUnk7F2029D8.cpp): a material
// library and three of its materials, a gradient and two clouds (one
// drifting round, one scrolling).
class TUnk7F2029D8 : public T2GUIElement {
public:
    TUnk7F2029D8(const TCHAR *a_szMatLib, const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive);
    virtual ~TUnk7F2029D8();
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Makes the three pictures.
    void Init(const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive);
    // Deletes the pictures.
    void Clear();
    // Moves picture a_iIndex (0 gradient, 1 turning cloud, 2 scrolling cloud).
    void UpdatePicture(TINT a_iIndex, TFLOAT a_fDeltaTime);
    void SetAlpha(TFLOAT a_fAlpha);
    TFLOAT GetPictureAlpha(TINT a_iIndex);

    T2GUIPolygon *m_apPicture[3]; // 0x4C
    TFLOAT m_fUnk58;              // 0x58: the turning cloud's angle
    TFLOAT m_fUnk5C;              // 0x5C: the scrolling cloud's offset
    TINT m_iUnk60;                // 0x60: the material library
};

#endif
