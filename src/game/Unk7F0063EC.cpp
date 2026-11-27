// Stub written by tools/gen_class_stubs.py: only the registration of
// class ALoadTimeProfiler: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ALoadTimeProfiler {
    TDECLARE_CLASS();

public:
    ALoadTimeProfiler() __asm__("fn_7F00645C");

    TUINT8 m_aUnk[0xa4];
};

TClass *ALoadTimeProfiler::GetClass() const { return &ms_oClass; }
TObject *ALoadTimeProfiler::CreateTObject() { return (TObject *)new ALoadTimeProfiler(); }
TObject *ALoadTimeProfiler::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ALoadTimeProfiler(); }
void ALoadTimeProfiler::InitialiseClass() {}
void ALoadTimeProfiler::DeinitialiseClass() {}
TClass ALoadTimeProfiler::ms_oClass("ALoadTimeProfiler", &TObject::ms_oClass, ALoadTimeProfiler::CreateTObject, ALoadTimeProfiler::CreateTObjectInPlace,
                       ALoadTimeProfiler::InitialiseClass, ALoadTimeProfiler::DeinitialiseClass, 0x10000,
                       sizeof(ALoadTimeProfiler), 4);
