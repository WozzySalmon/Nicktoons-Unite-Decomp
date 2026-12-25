#ifndef GAME_ADOOMSDAYTROOPERSHIELDED_H
#define GAME_ADOOMSDAYTROOPERSHIELDED_H

#include "game/ADoomsdayTrooper.h"

// A shielded Doomsday trooper (0x610 bytes). Its TClass parent and its
// constructor's parent are ADoomsdayTrooper; its main vtable _vt.24ADoomsdayTrooperShielded
// differs from lbl_800613A0 in only six slots (tools/vtdiff.py), so it
// derives from that shared class and declares only those six. The types and
// names come from the shared headers; the functions are from its vtable.
class ADoomsdayTrooperShielded : public ADoomsdayTrooper {
public:

public:
    TDECLARE_CLASS();

    ADoomsdayTrooperShielded(TINT a_iUnk = 0);
    virtual ~ADoomsdayTrooperShielded(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual TINT GetEnemyType(); // slot 145: returns 8
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual TINT IsShieldedType(); // slot 179: returns 1

};

#endif
