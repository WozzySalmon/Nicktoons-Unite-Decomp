#ifndef GAME_TUNK7F23AC6C_H
#define GAME_TUNK7F23AC6C_H

#include "toshi/Defines.h"

// One of the named objects ASSeqController looks up by name in
// fn_7F23AC6C. APropTriggerSS reads its word at 0x3C before starting a
// sequence with that name; the rest of the object is unknown here.
class TUnk7F23AC6C {
public:
    TUINT8 m_aUnk00[0x3C];
    TINT m_iUnk3C;
};

#endif
