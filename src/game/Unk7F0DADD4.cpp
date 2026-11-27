// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGhostSchedule: the TClass object, GetClass, the functions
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

class AGhostSchedule {
    TDECLARE_CLASS();

public:
    AGhostSchedule() __asm__("fn_7F0DAE3C");

    TUINT8 m_aUnk[0x7c];
};

TClass *AGhostSchedule::GetClass() const { return &ms_oClass; }
TObject *AGhostSchedule::CreateTObject() { return (TObject *)new AGhostSchedule(); }
TObject *AGhostSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGhostSchedule(); }
void AGhostSchedule::DeinitialiseClass() {}
TClass AGhostSchedule::ms_oClass("AGhostSchedule", &AEnemySchedule::ms_oClass, AGhostSchedule::CreateTObject, AGhostSchedule::CreateTObjectInPlace,
                       AGhostSchedule::InitialiseClass, AGhostSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AGhostSchedule), 16);
