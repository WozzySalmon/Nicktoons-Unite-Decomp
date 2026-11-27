// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupLife: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupSphere {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APickupLife : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APickupLife();

    APickupLife() __asm__("fn_7F144984");

    TUINT8 m_aUnk[0x234];
};

TClass *APickupLife::GetClass() const { return &ms_oClass; }
TObject *APickupLife::CreateTObject() { return new APickupLife(); }
TObject *APickupLife::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APickupLife(); }
void APickupLife::InitialiseClass() {}
void APickupLife::DeinitialiseClass() {}
TClass APickupLife::ms_oClass("APickupLife", &APickupSphere::ms_oClass, APickupLife::CreateTObject, APickupLife::CreateTObjectInPlace,
                       APickupLife::InitialiseClass, APickupLife::DeinitialiseClass, 0x10000,
                       sizeof(APickupLife), 16);
