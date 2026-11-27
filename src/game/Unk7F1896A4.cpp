// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileWaterCannon: the TClass object, GetClass, the functions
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

class AProjectileWaterCannon : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileWaterCannon();

    AProjectileWaterCannon() __asm__("fn_7F18973C");

    TUINT8 m_aUnk[0x54];
};

TClass *AProjectileWaterCannon::GetClass() const { return &ms_oClass; }
TObject *AProjectileWaterCannon::CreateTObject() { return new AProjectileWaterCannon(); }
TObject *AProjectileWaterCannon::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileWaterCannon(); }
void AProjectileWaterCannon::InitialiseClass() {}
void AProjectileWaterCannon::DeinitialiseClass() {}
TClass AProjectileWaterCannon::ms_oClass("AProjectileWaterCannon", &AProjectile::ms_oClass, AProjectileWaterCannon::CreateTObject, AProjectileWaterCannon::CreateTObjectInPlace,
                       AProjectileWaterCannon::InitialiseClass, AProjectileWaterCannon::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileWaterCannon), 16);
