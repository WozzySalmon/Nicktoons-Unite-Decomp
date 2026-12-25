#ifndef GAME_AGHOSTGENERIC_H
#define GAME_AGHOSTGENERIC_H

#include "game/AGhost.h"
#include "game/TModelSceneObjectView.h"

// The generic ghost enemy (0x470 bytes, the same size as AGhost, which owns
// all the data at 0x400..0x46F). It is a ghost with a mace, a locator bone
// and a callback on the counted object at 0xE0. The code is in
// src/game/AGhostGeneric.cpp (was game/AGhostGeneric.cpp).
class AGhostGeneric : public AGhost {
public:

    TDECLARE_CLASS();

public:
    AGhostGeneric();
    virtual ~AGhostGeneric();

    virtual void UpdateAttachments(); // slot 55
    virtual TINT GetEnemyType(); // slot 145
    static void UpdateAttachmentsCallback(void *a_pArg);
};

#endif
