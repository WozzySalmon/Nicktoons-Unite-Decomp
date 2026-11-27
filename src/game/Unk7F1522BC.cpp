// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTravelator: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropTrigger {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropTravelator : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropTravelator();

    APropTravelator() __asm__("fn_7F152354");

    TUINT8 m_aUnk[0x154];
};

TClass *APropTravelator::GetClass() const { return &ms_oClass; }
TObject *APropTravelator::CreateTObject() { return new APropTravelator(); }
TObject *APropTravelator::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropTravelator(); }
void APropTravelator::InitialiseClass() {}
void APropTravelator::DeinitialiseClass() {}
TClass APropTravelator::ms_oClass("APropTravelator", &APropTrigger::ms_oClass, APropTravelator::CreateTObject, APropTravelator::CreateTObjectInPlace,
                       APropTravelator::InitialiseClass, APropTravelator::DeinitialiseClass, 0x10000,
                       sizeof(APropTravelator), 16);
