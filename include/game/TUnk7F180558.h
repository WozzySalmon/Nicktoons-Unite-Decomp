#ifndef GAME_TUNK7F180558_H
#define GAME_TUNK7F180558_H

#include "toshi/TObject.h"
#include "game/ANTWorldEntity.h"

// The argument of the flare collision callback (fn_7F180914): the object at
// +0x34 is the search hit's TObject, whose ANTWorldEntity owner is reached
// with a reference cast in the source. Its own unit is still the original's
// code, so the class is named after that function's address.
class AFlareHitView {
public:
    TUINT8 m_aUnk[0x34]; // 0x0..0x33
    TObject *m_pObj34;   // 0x34
};

#endif
