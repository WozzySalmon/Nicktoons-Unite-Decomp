// Stub written by tools/gen_class_stubs.py: only the registration of
// class AModelLoader: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AModelLoader {
    TDECLARE_CLASS();

public:
    AModelLoader() __asm__("fn_7F05DCF4");

    TUINT8 m_aUnk[0x4];
};

TClass *AModelLoader::GetClass() const { return &ms_oClass; }
TObject *AModelLoader::CreateTObject() { return (TObject *)new AModelLoader(); }
TObject *AModelLoader::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AModelLoader(); }
TClass AModelLoader::ms_oClass("AModelLoader", &TObject::ms_oClass, AModelLoader::CreateTObject, AModelLoader::CreateTObjectInPlace,
                       AModelLoader::InitialiseClass, AModelLoader::DeinitialiseClass, 0x10000,
                       sizeof(AModelLoader), 4);
