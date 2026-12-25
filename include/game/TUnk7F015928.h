#ifndef GAME_TUNK7F015928_H
#define GAME_TUNK7F015928_H

#include "toshi/TSingleton.h"

// The singleton whose pointer is at lbl_80195664: 0x10 bytes, the
// TSingleton base at 0 and the vtable pointer at 0xC. Its constructor and
// deleting destructor are in src/game/Unk7F015928.cpp.
class TUnk7F015928 : public TSingleton<TUnk7F015928> {
public:
    TUnk7F015928();
    virtual ~TUnk7F015928();

    TINT m_iPictureShown; // 0x4
    TINT m_iCounterShown; // 0x8
};

#endif
