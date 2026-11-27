// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileAirBlastVortex: the TClass object, GetClass, the functions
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

class AProjectileAirBlastVortex : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileAirBlastVortex();

    AProjectileAirBlastVortex() __asm__("fn_7F1798F4");

    TUINT8 m_aUnk[0x164];
};

TClass *AProjectileAirBlastVortex::GetClass() const { return &ms_oClass; }
TObject *AProjectileAirBlastVortex::CreateTObject() { return new AProjectileAirBlastVortex(); }
TObject *AProjectileAirBlastVortex::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileAirBlastVortex(); }
void AProjectileAirBlastVortex::InitialiseClass() {}
void AProjectileAirBlastVortex::DeinitialiseClass() {}
TClass AProjectileAirBlastVortex::ms_oClass("AProjectileAirBlastVortex", &AProjectile::ms_oClass, AProjectileAirBlastVortex::CreateTObject, AProjectileAirBlastVortex::CreateTObjectInPlace,
                       AProjectileAirBlastVortex::InitialiseClass, AProjectileAirBlastVortex::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileAirBlastVortex), 16);
