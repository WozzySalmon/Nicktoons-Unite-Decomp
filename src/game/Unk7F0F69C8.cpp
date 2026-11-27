// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWalkerSchedule: the TClass object, GetClass, the functions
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

class AWalkerSchedule {
    TDECLARE_CLASS();

public:
    AWalkerSchedule() __asm__("fn_7F0F6A30");

    TUINT8 m_aUnk[0x58];
};

TClass *AWalkerSchedule::GetClass() const { return &ms_oClass; }
TObject *AWalkerSchedule::CreateTObject() { return (TObject *)new AWalkerSchedule(); }
TObject *AWalkerSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWalkerSchedule(); }
void AWalkerSchedule::DeinitialiseClass() {}
TClass AWalkerSchedule::ms_oClass("AWalkerSchedule", &AEnemySchedule::ms_oClass, AWalkerSchedule::CreateTObject, AWalkerSchedule::CreateTObjectInPlace,
                       AWalkerSchedule::InitialiseClass, AWalkerSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AWalkerSchedule), 4);
