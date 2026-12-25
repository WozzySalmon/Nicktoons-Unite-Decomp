#ifndef GAME_APROPDOORHOLD_H
#define GAME_APROPDOORHOLD_H

#include "game/APropDoor.h"
#include "toshi/T2Array.h"
#include "game/AEntityParams.h"
#include "game/ANTEntityManager.h"
#include "toshi/TPString8.h"

// A door that holds itself open while its child triggers are held (0x1C0
// bytes). It adds a float array at 0x1A0, an array of pooled entity names at
// 0x1A8 and their count at 0x1B0 to APropDoor; slot 34 reads the
// "ChildTriggers" property into those arrays. Its unit is
// game/APropDoorHold.cpp.
class APropDoorHold : public APropDoor {
    TDECLARE_CLASS();

public:
    APropDoorHold();
    virtual ~APropDoorHold(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    T2Array<TFLOAT, 2> m_afHoldTimes;           // 0x1A0..0x1A7
    T2Array<ANTWorldEntity *, 2> m_apHolders; // 0x1A8..0x1AF
    TINT m_iNumHolders;        // 0x1B0
    TUINT8 m_aUnk1B4[0xC]; // 0x1B4..0x1BF
};

#endif
