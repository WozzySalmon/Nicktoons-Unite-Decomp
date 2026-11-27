// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSwitch: the TClass object, GetClass, the functions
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

class APropSwitch : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSwitch();

    APropSwitch() __asm__("fn_7F156BE0");

    TUINT8 m_aUnk[0x174];
};

TClass *APropSwitch::GetClass() const { return &ms_oClass; }
TObject *APropSwitch::CreateTObject() { return new APropSwitch(); }
TObject *APropSwitch::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSwitch(); }
void APropSwitch::InitialiseClass() {}
void APropSwitch::DeinitialiseClass() {}
TClass APropSwitch::ms_oClass("APropSwitch", &AWorldPropAnimated::ms_oClass, APropSwitch::CreateTObject, APropSwitch::CreateTObjectInPlace,
                       APropSwitch::InitialiseClass, APropSwitch::DeinitialiseClass, 0x10000,
                       sizeof(APropSwitch), 16);
