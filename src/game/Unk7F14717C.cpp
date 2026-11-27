// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupPower: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupSmall {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APickupPower : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APickupPower();

    APickupPower() __asm__("fn_7F147214");

    TUINT8 m_aUnk[0x234];
};

TClass *APickupPower::GetClass() const { return &ms_oClass; }
TObject *APickupPower::CreateTObject() { return new APickupPower(); }
TObject *APickupPower::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APickupPower(); }
void APickupPower::InitialiseClass() {}
void APickupPower::DeinitialiseClass() {}
TClass APickupPower::ms_oClass("APickupPower", &APickupSmall::ms_oClass, APickupPower::CreateTObject, APickupPower::CreateTObjectInPlace,
                       APickupPower::InitialiseClass, APickupPower::DeinitialiseClass, 0x10000,
                       sizeof(APickupPower), 16);
