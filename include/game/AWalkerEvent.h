#ifndef GAME_AWALKEREVENT_H
#define GAME_AWALKEREVENT_H

#include "toshi/Defines.h"

// The event the walker receives in slot 76: a name pointer at +0x10.
class AWalkerEvent {
public:
    TUINT8 m_aUnk00[0x10]; // 0x00..0x0F
    const TCHAR *m_szName; // 0x10
};

#endif
