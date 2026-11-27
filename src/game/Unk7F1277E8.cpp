// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCalamitousBarrier: the TClass object, GetClass, the functions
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

class APropCalamitousBarrier : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropCalamitousBarrier();

    APropCalamitousBarrier() __asm__("fn_7F127C70");

    TUINT8 m_aUnk[0x1d4];
};

TClass *APropCalamitousBarrier::GetClass() const { return &ms_oClass; }
TObject *APropCalamitousBarrier::CreateTObject() { return new APropCalamitousBarrier(); }
TObject *APropCalamitousBarrier::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropCalamitousBarrier(); }
void APropCalamitousBarrier::InitialiseClass() {}
void APropCalamitousBarrier::DeinitialiseClass() {}
TClass APropCalamitousBarrier::ms_oClass("APropCalamitousBarrier", &AWorldPropAnimated::ms_oClass, APropCalamitousBarrier::CreateTObject, APropCalamitousBarrier::CreateTObjectInPlace,
                       APropCalamitousBarrier::InitialiseClass, APropCalamitousBarrier::DeinitialiseClass, 0x10000,
                       sizeof(APropCalamitousBarrier), 16);
