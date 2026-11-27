// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFleabotBossSchedule: the TClass object, GetClass, the functions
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

class AFleabotBossSchedule {
    TDECLARE_CLASS();

public:
    AFleabotBossSchedule() __asm__("fn_7F102BBC");

    TUINT8 m_aUnk[0x58];
};

TClass *AFleabotBossSchedule::GetClass() const { return &ms_oClass; }
TObject *AFleabotBossSchedule::CreateTObject() { return (TObject *)new AFleabotBossSchedule(); }
TObject *AFleabotBossSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFleabotBossSchedule(); }
void AFleabotBossSchedule::DeinitialiseClass() {}
TClass AFleabotBossSchedule::ms_oClass("AFleabotBossSchedule", &AEnemySchedule::ms_oClass, AFleabotBossSchedule::CreateTObject, AFleabotBossSchedule::CreateTObjectInPlace,
                       AFleabotBossSchedule::InitialiseClass, AFleabotBossSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AFleabotBossSchedule), 4);
