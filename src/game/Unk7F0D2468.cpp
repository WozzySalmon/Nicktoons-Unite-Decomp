// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADoomsdayTrooperSchedule: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemySchedule {
public:
    static TClass ms_oClass;
};

class ADoomsdayTrooperSchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x54];
};

TClass *ADoomsdayTrooperSchedule::GetClass() const { return &ms_oClass; }
void ADoomsdayTrooperSchedule::DeinitialiseClass() {}
TClass ADoomsdayTrooperSchedule::ms_oClass("ADoomsdayTrooperSchedule", &AEnemySchedule::ms_oClass, ADoomsdayTrooperSchedule::CreateTObject, ADoomsdayTrooperSchedule::CreateTObjectInPlace,
                       ADoomsdayTrooperSchedule::InitialiseClass, ADoomsdayTrooperSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ADoomsdayTrooperSchedule), 4);
