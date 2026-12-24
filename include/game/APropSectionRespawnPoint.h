#ifndef GAME_APROPSECTIONRESPAWNPOINT_H
#define GAME_APROPSECTIONRESPAWNPOINT_H

#include "game/APropTrigger.h"

// APropTrigger that remembers a spawn position in m_vecUnk110 and copies it
// into the player manager when a player enters it. Its slot 32 receives the
// TObject subobject of the entity that entered the trigger (as slot 72 does),
// and its slot 43 copies the position when that entity is a player.
class APropSectionRespawnPoint : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropSectionRespawnPoint();
    virtual ~APropSectionRespawnPoint();

    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(class AEntityParams *a_pProperties); // slot 34, second base slot 2
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    TINT m_iUnk100;              // 0x100
    TUINT8 m_aUnk104[0xC];       // 0x104
    TVector4 m_vecUnk110;        // 0x110
};

#endif
