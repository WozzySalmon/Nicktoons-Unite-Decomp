#ifndef GAME_AGUIMATERIALPICTURE_H
#define GAME_AGUIMATERIALPICTURE_H

#include "game/AGUIFadingPicture.h"

// An animated picture made from a material of the string table (0x124 bytes,
// constructor AGUIMaterialPicture::AGUIMaterialPicture, code in game/AGUIMaterialPicture.cpp;
// vtable _vt.19AGUIMaterialPicture). It is hidden, attached by its top and left, until shown.
// ACamera.h has an older partial declaration of this class.
class AGUIMaterialPicture : public AGUIFadingPicture {
public:
    AGUIMaterialPicture(const TCHAR *a_szName);
    virtual ~AGUIMaterialPicture();
};

#endif
