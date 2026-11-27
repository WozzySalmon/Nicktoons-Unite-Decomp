// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSwitchQuarterBackSmash: the TClass object, GetClass, the functions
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

class APropSwitchQuarterBackSmash : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSwitchQuarterBackSmash();

    APropSwitchQuarterBackSmash() __asm__("fn_7F157C74");

    TUINT8 m_aUnk[0x184];
};

TClass *APropSwitchQuarterBackSmash::GetClass() const { return &ms_oClass; }
TObject *APropSwitchQuarterBackSmash::CreateTObject() { return new APropSwitchQuarterBackSmash(); }
TObject *APropSwitchQuarterBackSmash::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSwitchQuarterBackSmash(); }
void APropSwitchQuarterBackSmash::InitialiseClass() {}
void APropSwitchQuarterBackSmash::DeinitialiseClass() {}
TClass APropSwitchQuarterBackSmash::ms_oClass("APropSwitchQuarterBackSmash", &APropSwitch::ms_oClass, APropSwitchQuarterBackSmash::CreateTObject, APropSwitchQuarterBackSmash::CreateTObjectInPlace,
                       APropSwitchQuarterBackSmash::InitialiseClass, APropSwitchQuarterBackSmash::DeinitialiseClass, 0x10000,
                       sizeof(APropSwitchQuarterBackSmash), 16);
