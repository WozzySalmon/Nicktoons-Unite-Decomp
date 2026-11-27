// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTrampPlatform: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropLift {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropTrampPlatform : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropTrampPlatform();

    APropTrampPlatform() __asm__("fn_7F150FB4");

    TUINT8 m_aUnk[0x274];
};

TClass *APropTrampPlatform::GetClass() const { return &ms_oClass; }
TObject *APropTrampPlatform::CreateTObject() { return new APropTrampPlatform(); }
TObject *APropTrampPlatform::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropTrampPlatform(); }
void APropTrampPlatform::InitialiseClass() {}
void APropTrampPlatform::DeinitialiseClass() {}
TClass APropTrampPlatform::ms_oClass("APropTrampPlatform", &APropLift::ms_oClass, APropTrampPlatform::CreateTObject, APropTrampPlatform::CreateTObjectInPlace,
                       APropTrampPlatform::InitialiseClass, APropTrampPlatform::DeinitialiseClass, 0x10000,
                       sizeof(APropTrampPlatform), 16);
