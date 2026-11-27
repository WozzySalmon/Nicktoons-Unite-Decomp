// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropPlatform: the TClass object, GetClass, the functions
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

class APropPlatform : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropPlatform();

    APropPlatform() __asm__("fn_7F14E730");

    TUINT8 m_aUnk[0x244];
};

TClass *APropPlatform::GetClass() const { return &ms_oClass; }
TObject *APropPlatform::CreateTObject() { return new APropPlatform(); }
TObject *APropPlatform::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropPlatform(); }
void APropPlatform::InitialiseClass() {}
void APropPlatform::DeinitialiseClass() {}
TClass APropPlatform::ms_oClass("APropPlatform", &AWorldPropAnimated::ms_oClass, APropPlatform::CreateTObject, APropPlatform::CreateTObjectInPlace,
                       APropPlatform::InitialiseClass, APropPlatform::DeinitialiseClass, 0x10000,
                       sizeof(APropPlatform), 16);
