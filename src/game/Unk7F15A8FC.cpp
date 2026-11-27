// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSeesaw: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropAnimated {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropSeesaw : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSeesaw();

    APropSeesaw() __asm__("fn_7F15A994");

    TUINT8 m_aUnk[0x194];
};

TClass *APropSeesaw::GetClass() const { return &ms_oClass; }
TObject *APropSeesaw::CreateTObject() { return new APropSeesaw(); }
TObject *APropSeesaw::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSeesaw(); }
void APropSeesaw::InitialiseClass() {}
void APropSeesaw::DeinitialiseClass() {}
TClass APropSeesaw::ms_oClass("APropSeesaw", &AWorldPropAnimated::ms_oClass, APropSeesaw::CreateTObject, APropSeesaw::CreateTObjectInPlace,
                       APropSeesaw::InitialiseClass, APropSeesaw::DeinitialiseClass, 0x10000,
                       sizeof(APropSeesaw), 16);
