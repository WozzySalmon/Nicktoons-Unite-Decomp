#ifndef GAME_ADOOMSDAYTROOPERUW_H
#define GAME_ADOOMSDAYTROOPERUW_H

#include "game/ADoomsdayTrooper.h"

// A 0x610-byte enemy (include/game/ADoomsdayTrooperUW.h). Its vtable is
// lbl_80062800 and its TClass object is at 0x8012850C. The only slot that
// differs from ADoomsdayTrooper is slot 145 (tools/vtdecl.py).
class ADoomsdayTrooperUW : public ADoomsdayTrooper {
public:

    TDECLARE_CLASS();

public:
    ADoomsdayTrooperUW();
    virtual ~ADoomsdayTrooperUW();

    virtual TINT GetEnemyType(); // slot 145: returns 7
};

#endif
