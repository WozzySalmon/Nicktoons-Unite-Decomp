// Stub written by tools/gen_class_stubs.py: only the registration of
// class APhaseSoldierSchedule: the TClass object, GetClass, the functions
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

class APhaseSoldierSchedule {
    TDECLARE_CLASS();

public:
    APhaseSoldierSchedule() __asm__("fn_7F0EDEC8");

    TUINT8 m_aUnk[0x54];
};

TClass *APhaseSoldierSchedule::GetClass() const { return &ms_oClass; }
TObject *APhaseSoldierSchedule::CreateTObject() { return (TObject *)new APhaseSoldierSchedule(); }
TObject *APhaseSoldierSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APhaseSoldierSchedule(); }
void APhaseSoldierSchedule::DeinitialiseClass() {}
TClass APhaseSoldierSchedule::ms_oClass("APhaseSoldierSchedule", &AEnemySchedule::ms_oClass, APhaseSoldierSchedule::CreateTObject, APhaseSoldierSchedule::CreateTObjectInPlace,
                       APhaseSoldierSchedule::InitialiseClass, APhaseSoldierSchedule::DeinitialiseClass, 0x10000,
                       sizeof(APhaseSoldierSchedule), 4);
