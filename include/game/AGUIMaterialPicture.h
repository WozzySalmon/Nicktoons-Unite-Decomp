#ifndef GAME_AGUIMATERIALPICTURE_H
#define GAME_AGUIMATERIALPICTURE_H

#include "game/AGUIFadingPicture.h"

// An animated picture made from a material of the string table (0x124 bytes,
// constructor fn_7F204B5C, code in game/AGUIMaterialPicture.cpp; vtable
// lbl_800A3400). It is hidden, attached by its top and left, until shown.
// ACamera.h has an older partial declaration of this class.
class AGUIMaterialPicture : public AGUIFadingPicture {
public:
    AGUIMaterialPicture(const TCHAR *a_szName);
    virtual ~AGUIMaterialPicture();
};

#endif
