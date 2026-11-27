// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupDamageBoost: the TClass object, GetClass, the functions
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

class APickupDamageBoost : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APickupDamageBoost();

    APickupDamageBoost() __asm__("fn_7F14304C");

    TUINT8 m_aUnk[0x404];
};

TClass *APickupDamageBoost::GetClass() const { return &ms_oClass; }
TObject *APickupDamageBoost::CreateTObject() { return new APickupDamageBoost(); }
TObject *APickupDamageBoost::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APickupDamageBoost(); }
void APickupDamageBoost::InitialiseClass() {}
void APickupDamageBoost::DeinitialiseClass() {}
TClass APickupDamageBoost::ms_oClass("APickupDamageBoost", &APickupSmall::ms_oClass, APickupDamageBoost::CreateTObject, APickupDamageBoost::CreateTObjectInPlace,
                       APickupDamageBoost::InitialiseClass, APickupDamageBoost::DeinitialiseClass, 0x10000,
                       sizeof(APickupDamageBoost), 16);
