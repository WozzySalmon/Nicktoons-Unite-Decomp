// Stub written by tools/gen_class_stubs.py: only the registration of
// class APlanktonSchedule: the TClass object, GetClass and the functions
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

class APlanktonSchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x54];
};

TClass *APlanktonSchedule::GetClass() const { return &ms_oClass; }
void APlanktonSchedule::DeinitialiseClass() {}
TClass APlanktonSchedule::ms_oClass("APlanktonSchedule", &AEnemySchedule::ms_oClass, APlanktonSchedule::CreateTObject, APlanktonSchedule::CreateTObjectInPlace,
                       APlanktonSchedule::InitialiseClass, APlanktonSchedule::DeinitialiseClass, 0x10000,
                       sizeof(APlanktonSchedule), 4);
