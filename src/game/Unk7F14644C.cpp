// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupMegaHealth: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupMega {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APickupMegaHealth : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APickupMegaHealth();

    APickupMegaHealth() __asm__("fn_7F1464E4");

    TUINT8 m_aUnk[0x2c4];
};

TClass *APickupMegaHealth::GetClass() const { return &ms_oClass; }
TObject *APickupMegaHealth::CreateTObject() { return new APickupMegaHealth(); }
TObject *APickupMegaHealth::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APickupMegaHealth(); }
void APickupMegaHealth::InitialiseClass() {}
void APickupMegaHealth::DeinitialiseClass() {}
TClass APickupMegaHealth::ms_oClass("APickupMegaHealth", &APickupMega::ms_oClass, APickupMegaHealth::CreateTObject, APickupMegaHealth::CreateTObjectInPlace,
                       APickupMegaHealth::InitialiseClass, APickupMegaHealth::DeinitialiseClass, 0x10000,
                       sizeof(APickupMegaHealth), 16);
