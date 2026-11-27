// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGoddardISDSchedule: the TClass object, GetClass, the functions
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

class AGoddardISDSchedule {
    TDECLARE_CLASS();

public:
    AGoddardISDSchedule() __asm__("fn_7F0EB2C4");

    TUINT8 m_aUnk[0x54];
};

TClass *AGoddardISDSchedule::GetClass() const { return &ms_oClass; }
TObject *AGoddardISDSchedule::CreateTObject() { return (TObject *)new AGoddardISDSchedule(); }
TObject *AGoddardISDSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGoddardISDSchedule(); }
void AGoddardISDSchedule::DeinitialiseClass() {}
TClass AGoddardISDSchedule::ms_oClass("AGoddardISDSchedule", &AEnemySchedule::ms_oClass, AGoddardISDSchedule::CreateTObject, AGoddardISDSchedule::CreateTObjectInPlace,
                       AGoddardISDSchedule::InitialiseClass, AGoddardISDSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AGoddardISDSchedule), 4);
