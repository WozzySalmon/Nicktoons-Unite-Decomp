// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropWater: the TClass object, GetClass, the functions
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

class APropWater : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropWater();

    APropWater() __asm__("fn_7F13B06C");

    TUINT8 m_aUnk[0x1a4];
};

TClass *APropWater::GetClass() const { return &ms_oClass; }
TObject *APropWater::CreateTObject() { return new APropWater(); }
TObject *APropWater::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropWater(); }
void APropWater::InitialiseClass() {}
void APropWater::DeinitialiseClass() {}
TClass APropWater::ms_oClass("APropWater", &AWorldPropStatic::ms_oClass, APropWater::CreateTObject, APropWater::CreateTObjectInPlace,
                       APropWater::InitialiseClass, APropWater::DeinitialiseClass, 0x10000,
                       sizeof(APropWater), 16);
