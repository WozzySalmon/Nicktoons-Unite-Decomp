// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASyndicateGruntSchedule: the TClass object, GetClass and the functions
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

class ASyndicateGruntSchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x54];
};

TClass *ASyndicateGruntSchedule::GetClass() const { return &ms_oClass; }
void ASyndicateGruntSchedule::DeinitialiseClass() {}
TClass ASyndicateGruntSchedule::ms_oClass("ASyndicateGruntSchedule", &AEnemySchedule::ms_oClass, ASyndicateGruntSchedule::CreateTObject, ASyndicateGruntSchedule::CreateTObjectInPlace,
                       ASyndicateGruntSchedule::InitialiseClass, ASyndicateGruntSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ASyndicateGruntSchedule), 4);
