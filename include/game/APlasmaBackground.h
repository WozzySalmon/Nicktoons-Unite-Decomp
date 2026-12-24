#ifndef GAME_APLASMABACKGROUND_H
#define GAME_APLASMABACKGROUND_H

#include "game/T2GUIElement.h"

class T2GUIPolygon;

// The plasma background (0x64 bytes, game/APlasmaBackground.cpp): a material
// library and three of its materials, a gradient and two clouds (one
// drifting round, one scrolling).
class APlasmaBackground : public T2GUIElement {
public:
    APlasmaBackground(const TCHAR *a_szMatLib, const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive);
    virtual ~APlasmaBackground();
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
    TFLOAT m_fCloudAngle;              // 0x58: the turning cloud's angle
    TFLOAT m_fCloudOffset;              // 0x5C: the scrolling cloud's offset
    TINT m_iLibrary;                // 0x60: the material library
};

#endif
