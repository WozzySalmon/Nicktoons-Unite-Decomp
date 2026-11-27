// Stub written by tools/gen_class_stubs.py: only the registration of
// classes TResource and TNullResource: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TResource {
    TDECLARE_CLASS();

public:
    TResource() __asm__("fn_7F2A65D4");

    TUINT8 m_aUnk[0x28];
};

class TNullResource {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x28];
};

TClass *TResource::GetClass() const { return &ms_oClass; }
TObject *TResource::CreateTObject() { return (TObject *)new TResource(); }
TObject *TResource::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TResource(); }
void TResource::InitialiseClass() {}
void TResource::DeinitialiseClass() {}
TClass TResource::ms_oClass("TResource", &TObject::ms_oClass, TResource::CreateTObject, TResource::CreateTObjectInPlace,
                       TResource::InitialiseClass, TResource::DeinitialiseClass, 0x10000,
                       sizeof(TResource), 4);

TDEFINE_CLASS_EXTERN(TNullResource, TResource, 0x10000, 4);
