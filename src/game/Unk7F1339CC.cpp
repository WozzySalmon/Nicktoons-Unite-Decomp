// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropPrism: the TClass object, GetClass, the functions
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

class APropPrism : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropPrism();

    APropPrism() __asm__("fn_7F133A64");

    TUINT8 m_aUnk[0x164];
};

TClass *APropPrism::GetClass() const { return &ms_oClass; }
TObject *APropPrism::CreateTObject() { return new APropPrism(); }
TObject *APropPrism::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropPrism(); }
void APropPrism::InitialiseClass() {}
void APropPrism::DeinitialiseClass() {}
TClass APropPrism::ms_oClass("APropPrism", &AWorldPropStatic::ms_oClass, APropPrism::CreateTObject, APropPrism::CreateTObjectInPlace,
                       APropPrism::InitialiseClass, APropPrism::DeinitialiseClass, 0x10000,
                       sizeof(APropPrism), 16);
