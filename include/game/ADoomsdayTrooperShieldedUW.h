#ifndef GAME_ADOOMSDAYTROOPERSHIELDEDuw_H
#define GAME_ADOOMSDAYTROOPERSHIELDEDuw_H

#include "game/ADoomsdayTrooperShielded.h"

// A 0x610-byte shielded Doomsday trooper ("underwater"). Its vtable is
// _vt.26ADoomsdayTrooperShieldedUW.12TUnk7F0BC9B8 for TObject, _vt.26ADoomsdayTrooperShieldedUW for
// the entity chain; the only slot that differs from ADoomsdayTrooperShielded is slot 145 (returns
// 9).
class ADoomsdayTrooperShieldedUW : public ADoomsdayTrooperShielded {
public:

    TDECLARE_CLASS();

public:
    ADoomsdayTrooperShieldedUW();
    virtual ~ADoomsdayTrooperShieldedUW();
    virtual TINT GetEnemyType(); // slot 145: returns 9
};

#endif
