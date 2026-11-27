// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileWaterBomb: the TClass object, GetClass, the functions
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

class AProjectileWaterBomb : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileWaterBomb();

    AProjectileWaterBomb() __asm__("fn_7F1754F8");

    TUINT8 m_aUnk[0x64];
};

TClass *AProjectileWaterBomb::GetClass() const { return &ms_oClass; }
TObject *AProjectileWaterBomb::CreateTObject() { return new AProjectileWaterBomb(); }
TObject *AProjectileWaterBomb::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileWaterBomb(); }
void AProjectileWaterBomb::InitialiseClass() {}
void AProjectileWaterBomb::DeinitialiseClass() {}
TClass AProjectileWaterBomb::ms_oClass("AProjectileWaterBomb", &AProjectile::ms_oClass, AProjectileWaterBomb::CreateTObject, AProjectileWaterBomb::CreateTObjectInPlace,
                       AProjectileWaterBomb::InitialiseClass, AProjectileWaterBomb::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileWaterBomb), 16);
