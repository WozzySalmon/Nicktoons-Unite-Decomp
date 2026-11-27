// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVladSchedule: the TClass object, GetClass, the functions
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

class AVladSchedule {
    TDECLARE_CLASS();

public:
    AVladSchedule() __asm__("fn_7F0F2000");

    TUINT8 m_aUnk[0x54];
};

TClass *AVladSchedule::GetClass() const { return &ms_oClass; }
TObject *AVladSchedule::CreateTObject() { return (TObject *)new AVladSchedule(); }
TObject *AVladSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVladSchedule(); }
void AVladSchedule::DeinitialiseClass() {}
TClass AVladSchedule::ms_oClass("AVladSchedule", &AEnemySchedule::ms_oClass, AVladSchedule::CreateTObject, AVladSchedule::CreateTObjectInPlace,
                       AVladSchedule::InitialiseClass, AVladSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AVladSchedule), 4);
