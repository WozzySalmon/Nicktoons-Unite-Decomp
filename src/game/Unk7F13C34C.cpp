// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropWaterCrater: the TClass object, GetClass, the functions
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

class APropWaterCrater : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropWaterCrater();

    APropWaterCrater() __asm__("fn_7F13C3E4");

    TUINT8 m_aUnk[0x104];
};

TClass *APropWaterCrater::GetClass() const { return &ms_oClass; }
TObject *APropWaterCrater::CreateTObject() { return new APropWaterCrater(); }
TObject *APropWaterCrater::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropWaterCrater(); }
void APropWaterCrater::InitialiseClass() {}
void APropWaterCrater::DeinitialiseClass() {}
TClass APropWaterCrater::ms_oClass("APropWaterCrater", &AWorldPropStatic::ms_oClass, APropWaterCrater::CreateTObject, APropWaterCrater::CreateTObjectInPlace,
                       APropWaterCrater::InitialiseClass, APropWaterCrater::DeinitialiseClass, 0x10000,
                       sizeof(APropWaterCrater), 16);
