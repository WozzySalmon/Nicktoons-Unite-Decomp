// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTramp: the TClass object, GetClass, the functions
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

class APropTramp : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropTramp();

    APropTramp() __asm__("fn_7F15C2A0");

    TUINT8 m_aUnk[0x184];
};

TClass *APropTramp::GetClass() const { return &ms_oClass; }
TObject *APropTramp::CreateTObject() { return new APropTramp(); }
TObject *APropTramp::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropTramp(); }
void APropTramp::InitialiseClass() {}
void APropTramp::DeinitialiseClass() {}
TClass APropTramp::ms_oClass("APropTramp", &AWorldPropAnimated::ms_oClass, APropTramp::CreateTObject, APropTramp::CreateTObjectInPlace,
                       APropTramp::InitialiseClass, APropTramp::DeinitialiseClass, 0x10000,
                       sizeof(APropTramp), 16);
