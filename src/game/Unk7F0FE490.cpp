// Stub written by tools/gen_class_stubs.py: only the registration of
// class AMiniFleabotSchedule: the TClass object, GetClass, the functions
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

class AMiniFleabotSchedule {
    TDECLARE_CLASS();

public:
    AMiniFleabotSchedule() __asm__("fn_7F0FE598");

    TUINT8 m_aUnk[0x5c];
};

TClass *AMiniFleabotSchedule::GetClass() const { return &ms_oClass; }
TObject *AMiniFleabotSchedule::CreateTObject() { return (TObject *)new AMiniFleabotSchedule(); }
TObject *AMiniFleabotSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AMiniFleabotSchedule(); }
void AMiniFleabotSchedule::DeinitialiseClass() {}
TClass AMiniFleabotSchedule::ms_oClass("AMiniFleabotSchedule", &AEnemySchedule::ms_oClass, AMiniFleabotSchedule::CreateTObject, AMiniFleabotSchedule::CreateTObjectInPlace,
                       AMiniFleabotSchedule::InitialiseClass, AMiniFleabotSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AMiniFleabotSchedule), 4);
