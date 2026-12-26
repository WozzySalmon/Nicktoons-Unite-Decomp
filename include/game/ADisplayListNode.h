#ifndef GAME_ADISPLAYLISTNODE_H
#define GAME_ADISPLAYLISTNODE_H

#include "toshi/Defines.h"

// A part of an effect mesh, like ASkinSubMesh.
struct ADisplayListNode {
    void *m_pDisplayList;       // 0x0
    TUINT m_uiDisplayListSize;  // 0x4
    TUINT32 m_uiNumVertices;    // 0x8: how many it draws; not read
    TUINT8 m_auiBones[10];      // 0xC: 0xFF ends the list
};

#endif
