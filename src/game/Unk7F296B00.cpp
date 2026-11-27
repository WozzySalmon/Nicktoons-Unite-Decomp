// Stub written by tools/gen_class_stubs.py: only the registration of
// class TTimer: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TTask {
public:
    static TClass ms_oClass;
};

class TTimer {
    TDECLARE_CLASS();

public:
    TTimer() __asm__("fn_7F296BE0");

    TUINT8 m_aUnk[0x3c];
};

TClass *TTimer::GetClass() const { return &ms_oClass; }
TObject *TTimer::CreateTObject() { return (TObject *)new TTimer(); }
TObject *TTimer::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TTimer(); }
void TTimer::InitialiseClass() {}
void TTimer::DeinitialiseClass() {}
TClass TTimer::ms_oClass("TTimer", &TTask::ms_oClass, TTimer::CreateTObject, TTimer::CreateTObjectInPlace,
                       TTimer::InitialiseClass, TTimer::DeinitialiseClass, 0x10000,
                       sizeof(TTimer), 4);
