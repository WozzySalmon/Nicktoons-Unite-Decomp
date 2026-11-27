// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACalamitousSchedule: the TClass object, GetClass and the functions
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

class ACalamitousSchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x54];
};

TClass *ACalamitousSchedule::GetClass() const { return &ms_oClass; }
void ACalamitousSchedule::DeinitialiseClass() {}
TClass ACalamitousSchedule::ms_oClass("ACalamitousSchedule", &AEnemySchedule::ms_oClass, ACalamitousSchedule::CreateTObject, ACalamitousSchedule::CreateTObjectInPlace,
                       ACalamitousSchedule::InitialiseClass, ACalamitousSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ACalamitousSchedule), 4);
