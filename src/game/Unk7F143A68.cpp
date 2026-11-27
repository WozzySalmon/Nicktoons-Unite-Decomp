// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupHealth: the TClass object, GetClass, the functions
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

class APickupHealth : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APickupHealth();

    APickupHealth() __asm__("fn_7F143B00");

    TUINT8 m_aUnk[0x234];
};

TClass *APickupHealth::GetClass() const { return &ms_oClass; }
TObject *APickupHealth::CreateTObject() { return new APickupHealth(); }
TObject *APickupHealth::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APickupHealth(); }
void APickupHealth::InitialiseClass() {}
void APickupHealth::DeinitialiseClass() {}
TClass APickupHealth::ms_oClass("APickupHealth", &APickupSmall::ms_oClass, APickupHealth::CreateTObject, APickupHealth::CreateTObjectInPlace,
                       APickupHealth::InitialiseClass, APickupHealth::DeinitialiseClass, 0x10000,
                       sizeof(APickupHealth), 16);
