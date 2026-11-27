// Stub written by tools/gen_class_stubs.py: only the registration of
// class APopperSchedule: the TClass object, GetClass, the functions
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

class APopperSchedule {
    TDECLARE_CLASS();

public:
    APopperSchedule() __asm__("fn_7F105BB8");

    TUINT8 m_aUnk[0x54];
};

TClass *APopperSchedule::GetClass() const { return &ms_oClass; }
TObject *APopperSchedule::CreateTObject() { return (TObject *)new APopperSchedule(); }
TObject *APopperSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APopperSchedule(); }
void APopperSchedule::DeinitialiseClass() {}
TClass APopperSchedule::ms_oClass("APopperSchedule", &AEnemySchedule::ms_oClass, APopperSchedule::CreateTObject, APopperSchedule::CreateTObjectInPlace,
                       APopperSchedule::InitialiseClass, APopperSchedule::DeinitialiseClass, 0x10000,
                       sizeof(APopperSchedule), 4);
