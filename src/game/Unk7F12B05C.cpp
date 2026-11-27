// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropFleabossGenerator: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropStatic {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropFleabossGenerator : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropFleabossGenerator();

    APropFleabossGenerator() __asm__("fn_7F12B0F4");

    TUINT8 m_aUnk[0x174];
};

TClass *APropFleabossGenerator::GetClass() const { return &ms_oClass; }
TObject *APropFleabossGenerator::CreateTObject() { return new APropFleabossGenerator(); }
TObject *APropFleabossGenerator::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropFleabossGenerator(); }
void APropFleabossGenerator::InitialiseClass() {}
void APropFleabossGenerator::DeinitialiseClass() {}
TClass APropFleabossGenerator::ms_oClass("APropFleabossGenerator", &AWorldPropStatic::ms_oClass, APropFleabossGenerator::CreateTObject, APropFleabossGenerator::CreateTObjectInPlace,
                       APropFleabossGenerator::InitialiseClass, APropFleabossGenerator::DeinitialiseClass, 0x10000,
                       sizeof(APropFleabossGenerator), 16);
