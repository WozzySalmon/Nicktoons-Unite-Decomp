// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropStamper: the TClass object, GetClass, the functions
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

class APropStamper : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropStamper();

    APropStamper() __asm__("fn_7F138818");

    TUINT8 m_aUnk[0x224];
};

TClass *APropStamper::GetClass() const { return &ms_oClass; }
TObject *APropStamper::CreateTObject() { return new APropStamper(); }
TObject *APropStamper::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropStamper(); }
void APropStamper::InitialiseClass() {}
void APropStamper::DeinitialiseClass() {}
TClass APropStamper::ms_oClass("APropStamper", &AWorldPropAnimated::ms_oClass, APropStamper::CreateTObject, APropStamper::CreateTObjectInPlace,
                       APropStamper::InitialiseClass, APropStamper::DeinitialiseClass, 0x10000,
                       sizeof(APropStamper), 16);
