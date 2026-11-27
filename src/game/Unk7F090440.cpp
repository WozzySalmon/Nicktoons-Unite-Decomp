// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADanny: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class ADanny : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ADanny();

    ADanny() __asm__("fn_7F0904D8");

    TUINT8 m_aUnk[0x574];
};

TClass *ADanny::GetClass() const { return &ms_oClass; }
TObject *ADanny::CreateTObject() { return new ADanny(); }
TObject *ADanny::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADanny(); }
void ADanny::InitialiseClass() {}
void ADanny::DeinitialiseClass() {}
TClass ADanny::ms_oClass("ADanny", &APlayerEntity::ms_oClass, ADanny::CreateTObject, ADanny::CreateTObjectInPlace,
                       ADanny::InitialiseClass, ADanny::DeinitialiseClass, 0x10000,
                       sizeof(ADanny), 16);
