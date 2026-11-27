// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADoomsdayTrooperSchedule: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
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

public:
    ADoomsdayTrooperSchedule() __asm__("fn_7F0D24D0");

    TUINT8 m_aUnk[0x54];
};

TClass *ADoomsdayTrooperSchedule::GetClass() const { return &ms_oClass; }
TObject *ADoomsdayTrooperSchedule::CreateTObject() { return (TObject *)new ADoomsdayTrooperSchedule(); }
TObject *ADoomsdayTrooperSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADoomsdayTrooperSchedule(); }
void ADoomsdayTrooperSchedule::DeinitialiseClass() {}
TClass ADoomsdayTrooperSchedule::ms_oClass("ADoomsdayTrooperSchedule", &AEnemySchedule::ms_oClass, ADoomsdayTrooperSchedule::CreateTObject, ADoomsdayTrooperSchedule::CreateTObjectInPlace,
                       ADoomsdayTrooperSchedule::InitialiseClass, ADoomsdayTrooperSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ADoomsdayTrooperSchedule), 4);
