// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADoodleBobSchedule: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AAISchedule {
public:
    static TClass ms_oClass;
};

class ADoodleBobSchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x3c];
};

TClass *ADoodleBobSchedule::GetClass() const { return &ms_oClass; }
void ADoodleBobSchedule::DeinitialiseClass() {}
TClass ADoodleBobSchedule::ms_oClass("ADoodleBobSchedule", &AAISchedule::ms_oClass, ADoodleBobSchedule::CreateTObject, ADoodleBobSchedule::CreateTObjectInPlace,
                       ADoodleBobSchedule::InitialiseClass, ADoodleBobSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ADoodleBobSchedule), 4);
