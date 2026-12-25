#ifndef GAME_AHUDRECORD_H
#define GAME_AHUDRECORD_H

#include "toshi/Defines.h"

// A walk-bar's record (0x24 bytes), passed by value to APictureHudElement::SetHudRecord.
struct AHudRecord {
    void *m_pName;
    const TCHAR *m_szPicture;
    void *m_pFont;
    void *m_pTextX;
    void *m_pTextY;
    void *m_pShadowX;
    void *m_pShadowY;
    void *m_pPictureX;
    void *m_pPictureY;
};

#endif
