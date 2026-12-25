#ifndef GAME_AGHOSTGUARD_H
#define GAME_AGHOSTGUARD_H

#include "game/AGhost.h"
#include "game/TModelSceneObjectView.h"

// The ghost guard (0x470 bytes, the same size as AGhost, which owns the data
// at 0x400..0x46F): a ghost with an electric baton, a locator bone and a
// callback on the counted model reached through the component at 0xE0. Its
// code is in src/game/AGhostGuard.cpp (was game/AGhostGuard.cpp). The slots
// below are the ones that differ from AGhostGeneric's vtable
// (tools/vtdecl.py on lbl_80064E28 against lbl_80066120).
class AGhostGuard : public AGhost {
public:

    TDECLARE_CLASS();

public:
    AGhostGuard();
    virtual ~AGhostGuard();

    virtual void PostCreate(); // slot 35
    virtual void UpdateAttachments(); // slot 55
    virtual void GetIceCubeSize(TVector4 &a_rOut); // slot 57
    virtual TINT Unk7F080474(); // slot 107
    virtual TINT GetEnemyType(); // slot 145

    // The model's callback: its argument is the ghost.
    static void UpdateAttachmentsCallback(void *a_pArg);
};

#endif
