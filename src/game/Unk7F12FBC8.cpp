// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropGoddard: the TClass object, GetClass, the functions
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

class APropGoddard : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropGoddard();

    APropGoddard() __asm__("fn_7F12FC60");

    TUINT8 m_aUnk[0x174];
};

TClass *APropGoddard::GetClass() const { return &ms_oClass; }
TObject *APropGoddard::CreateTObject() { return new APropGoddard(); }
TObject *APropGoddard::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropGoddard(); }
void APropGoddard::InitialiseClass() {}
void APropGoddard::DeinitialiseClass() {}
TClass APropGoddard::ms_oClass("APropGoddard", &AWorldPropAnimated::ms_oClass, APropGoddard::CreateTObject, APropGoddard::CreateTObjectInPlace,
                       APropGoddard::InitialiseClass, APropGoddard::DeinitialiseClass, 0x10000,
                       sizeof(APropGoddard), 16);
