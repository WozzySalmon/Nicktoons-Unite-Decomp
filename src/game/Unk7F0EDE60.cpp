// Stub written by tools/gen_class_stubs.py: only the registration of
// class APhaseSoldierSchedule: the TClass object, GetClass and the functions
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

class APhaseSoldierSchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x54];
};

TClass *APhaseSoldierSchedule::GetClass() const { return &ms_oClass; }
void APhaseSoldierSchedule::DeinitialiseClass() {}
TClass APhaseSoldierSchedule::ms_oClass("APhaseSoldierSchedule", &AEnemySchedule::ms_oClass, APhaseSoldierSchedule::CreateTObject, APhaseSoldierSchedule::CreateTObjectInPlace,
                       APhaseSoldierSchedule::InitialiseClass, APhaseSoldierSchedule::DeinitialiseClass, 0x10000,
                       sizeof(APhaseSoldierSchedule), 4);
