// Stub written by tools/gen_class_stubs.py: only the registration of
// class PProperties: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class PProperties {
    TDECLARE_CLASS();

public:
    PProperties() __asm__("fn_7F285684");

    TUINT8 m_aUnk[0x14];
};

TClass *PProperties::GetClass() const { return &ms_oClass; }
TObject *PProperties::CreateTObject() { return (TObject *)new PProperties(); }
TObject *PProperties::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) PProperties(); }
void PProperties::InitialiseClass() {}
void PProperties::DeinitialiseClass() {}
TClass PProperties::ms_oClass("PProperties", &TObject::ms_oClass, PProperties::CreateTObject, PProperties::CreateTObjectInPlace,
                       PProperties::InitialiseClass, PProperties::DeinitialiseClass, 0x10000,
                       sizeof(PProperties), 4);
