// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileAirBlast: the TClass object, GetClass, the functions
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

class AProjectileAirBlast : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileAirBlast();

    AProjectileAirBlast() __asm__("fn_7F17724C");

    TUINT8 m_aUnk[0x54];
};

TClass *AProjectileAirBlast::GetClass() const { return &ms_oClass; }
TObject *AProjectileAirBlast::CreateTObject() { return new AProjectileAirBlast(); }
TObject *AProjectileAirBlast::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileAirBlast(); }
void AProjectileAirBlast::InitialiseClass() {}
void AProjectileAirBlast::DeinitialiseClass() {}
TClass AProjectileAirBlast::ms_oClass("AProjectileAirBlast", &AProjectile::ms_oClass, AProjectileAirBlast::CreateTObject, AProjectileAirBlast::CreateTObjectInPlace,
                       AProjectileAirBlast::InitialiseClass, AProjectileAirBlast::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileAirBlast), 16);
