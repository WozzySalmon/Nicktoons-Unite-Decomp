// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileAirBlastGrenade: the TClass object, GetClass, the functions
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

class AProjectileAirBlastGrenade : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileAirBlastGrenade();

    AProjectileAirBlastGrenade() __asm__("fn_7F1784F4");

    TUINT8 m_aUnk[0xc4];
};

TClass *AProjectileAirBlastGrenade::GetClass() const { return &ms_oClass; }
TObject *AProjectileAirBlastGrenade::CreateTObject() { return new AProjectileAirBlastGrenade(); }
TObject *AProjectileAirBlastGrenade::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileAirBlastGrenade(); }
void AProjectileAirBlastGrenade::InitialiseClass() {}
void AProjectileAirBlastGrenade::DeinitialiseClass() {}
TClass AProjectileAirBlastGrenade::ms_oClass("AProjectileAirBlastGrenade", &AProjectile::ms_oClass, AProjectileAirBlastGrenade::CreateTObject, AProjectileAirBlastGrenade::CreateTObjectInPlace,
                       AProjectileAirBlastGrenade::InitialiseClass, AProjectileAirBlastGrenade::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileAirBlastGrenade), 16);
