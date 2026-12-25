#ifndef GAME_ADISPLAYLISTNODE_H
#define GAME_ADISPLAYLISTNODE_H

#include "toshi/Defines.h"

struct ADisplayListNode {
    TINT m_iDisplayList;
    TINT m_iDisplayListSize;
    TUINT8 m_aPad8[4];
    TUINT8 m_aUnkC[10];
};

#endif
