// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupMegaPower: the TClass object, GetClass, the functions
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

class APickupMegaPower : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APickupMegaPower();

    APickupMegaPower() __asm__("fn_7F1467E0");

    TUINT8 m_aUnk[0x2c4];
};

TClass *APickupMegaPower::GetClass() const { return &ms_oClass; }
TObject *APickupMegaPower::CreateTObject() { return new APickupMegaPower(); }
TObject *APickupMegaPower::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APickupMegaPower(); }
void APickupMegaPower::InitialiseClass() {}
void APickupMegaPower::DeinitialiseClass() {}
TClass APickupMegaPower::ms_oClass("APickupMegaPower", &APickupMega::ms_oClass, APickupMegaPower::CreateTObject, APickupMegaPower::CreateTObjectInPlace,
                       APickupMegaPower::InitialiseClass, APickupMegaPower::DeinitialiseClass, 0x10000,
                       sizeof(APickupMegaPower), 16);
