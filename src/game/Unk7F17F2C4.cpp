// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileDrip: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectile {
public:
    static TClass ms_oClass;
};

// A base class with 0x8 bytes of data before TObject.
class TStubBase8 {
    TUINT8 m_aUnk[0x8];
};

class AProjectileDrip : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileDrip();

    AProjectileDrip() __asm__("fn_7F17F35C");

    TUINT8 m_aUnk[0x54];
};

TClass *AProjectileDrip::GetClass() const { return &ms_oClass; }
TObject *AProjectileDrip::CreateTObject() { return new AProjectileDrip(); }
TObject *AProjectileDrip::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileDrip(); }
void AProjectileDrip::InitialiseClass() {}
void AProjectileDrip::DeinitialiseClass() {}
TClass AProjectileDrip::ms_oClass("AProjectileDrip", &AProjectile::ms_oClass, AProjectileDrip::CreateTObject, AProjectileDrip::CreateTObjectInPlace,
                       AProjectileDrip::InitialiseClass, AProjectileDrip::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileDrip), 16);
