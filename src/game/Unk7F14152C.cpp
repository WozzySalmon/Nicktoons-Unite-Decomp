// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropDoorElectric: the TClass object, GetClass, the functions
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

class APropDoorElectric : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropDoorElectric();

    APropDoorElectric() __asm__("fn_7F141AFC");

    TUINT8 m_aUnk[0x194];
};

TClass *APropDoorElectric::GetClass() const { return &ms_oClass; }
TObject *APropDoorElectric::CreateTObject() { return new APropDoorElectric(); }
TObject *APropDoorElectric::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropDoorElectric(); }
void APropDoorElectric::InitialiseClass() {}
void APropDoorElectric::DeinitialiseClass() {}
TClass APropDoorElectric::ms_oClass("APropDoorElectric", &AWorldPropStatic::ms_oClass, APropDoorElectric::CreateTObject, APropDoorElectric::CreateTObjectInPlace,
                       APropDoorElectric::InitialiseClass, APropDoorElectric::DeinitialiseClass, 0x10000,
                       sizeof(APropDoorElectric), 16);
