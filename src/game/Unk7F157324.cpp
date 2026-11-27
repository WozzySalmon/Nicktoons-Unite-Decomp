// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSwitchPressure: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropSwitch {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropSwitchPressure : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSwitchPressure();

    APropSwitchPressure() __asm__("fn_7F1573BC");

    TUINT8 m_aUnk[0x194];
};

TClass *APropSwitchPressure::GetClass() const { return &ms_oClass; }
TObject *APropSwitchPressure::CreateTObject() { return new APropSwitchPressure(); }
TObject *APropSwitchPressure::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSwitchPressure(); }
void APropSwitchPressure::InitialiseClass() {}
void APropSwitchPressure::DeinitialiseClass() {}
TClass APropSwitchPressure::ms_oClass("APropSwitchPressure", &APropSwitch::ms_oClass, APropSwitchPressure::CreateTObject, APropSwitchPressure::CreateTObjectInPlace,
                       APropSwitchPressure::InitialiseClass, APropSwitchPressure::DeinitialiseClass, 0x10000,
                       sizeof(APropSwitchPressure), 16);
