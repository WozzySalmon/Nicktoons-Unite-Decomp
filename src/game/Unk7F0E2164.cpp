// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGiantClamSchedule: the TClass object, GetClass, the functions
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

class AGiantClamSchedule {
    TDECLARE_CLASS();

public:
    AGiantClamSchedule() __asm__("fn_7F0E22D4");

    TUINT8 m_aUnk[0x54];
};

TClass *AGiantClamSchedule::GetClass() const { return &ms_oClass; }
TObject *AGiantClamSchedule::CreateTObject() { return (TObject *)new AGiantClamSchedule(); }
TObject *AGiantClamSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGiantClamSchedule(); }
void AGiantClamSchedule::DeinitialiseClass() {}
TClass AGiantClamSchedule::ms_oClass("AGiantClamSchedule", &AEnemySchedule::ms_oClass, AGiantClamSchedule::CreateTObject, AGiantClamSchedule::CreateTObjectInPlace,
                       AGiantClamSchedule::InitialiseClass, AGiantClamSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AGiantClamSchedule), 4);
