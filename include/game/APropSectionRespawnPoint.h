#ifndef GAME_APROPSECTIONRESPAWNPOINT_H
#define GAME_APROPSECTIONRESPAWNPOINT_H

#include "game/APropTrigger.h"

// APropTrigger that remembers a spawn position in m_vRespawnPoint and copies it
// into the player manager when a player enters it. Its slot 32 receives the
// TObject subobject of the entity that entered the trigger (as slot 72 does),
// and its slot 43 copies the position when that entity is a player.
class TPString8;
class APropSectionRespawnPoint : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropSectionRespawnPoint();
    virtual ~APropSectionRespawnPoint();

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34, second base slot 2
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    TINT m_iReached;              // 0x100
    TUINT8 m_aUnk104[0xC];       // 0x104
    TVector4 m_vRespawnPoint;        // 0x110
};

#endif
