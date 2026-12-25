#ifndef GAME_ADISPLAYLISTNODE_H
#define GAME_ADISPLAYLISTNODE_H

#include "toshi/Defines.h"

struct ADisplayListNode {
    void *m_pDisplayList;       // 0x0
    TUINT m_uiDisplayListSize;  // 0x4
    TUINT8 m_aPad8[4];
    TUINT8 m_aUnkC[10];
};

#endif
