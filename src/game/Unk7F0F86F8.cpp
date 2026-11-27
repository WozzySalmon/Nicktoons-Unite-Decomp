// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGhostRatSchedule: the TClass object, GetClass, the functions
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

class AGhostRatSchedule {
    TDECLARE_CLASS();

public:
    AGhostRatSchedule() __asm__("fn_7F0F8760");

    TUINT8 m_aUnk[0x5c];
};

TClass *AGhostRatSchedule::GetClass() const { return &ms_oClass; }
TObject *AGhostRatSchedule::CreateTObject() { return (TObject *)new AGhostRatSchedule(); }
TObject *AGhostRatSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGhostRatSchedule(); }
void AGhostRatSchedule::DeinitialiseClass() {}
TClass AGhostRatSchedule::ms_oClass("AGhostRatSchedule", &AEnemySchedule::ms_oClass, AGhostRatSchedule::CreateTObject, AGhostRatSchedule::CreateTObjectInPlace,
                       AGhostRatSchedule::InitialiseClass, AGhostRatSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AGhostRatSchedule), 4);
