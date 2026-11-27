// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGorillaSchedule: the TClass object, GetClass and the functions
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

class AGorillaSchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x3c];
};

TClass *AGorillaSchedule::GetClass() const { return &ms_oClass; }
void AGorillaSchedule::DeinitialiseClass() {}
TClass AGorillaSchedule::ms_oClass("AGorillaSchedule", &AAISchedule::ms_oClass, AGorillaSchedule::CreateTObject, AGorillaSchedule::CreateTObjectInPlace,
                       AGorillaSchedule::InitialiseClass, AGorillaSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AGorillaSchedule), 4);
