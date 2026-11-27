// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileGruntBomb: the TClass object, GetClass, the functions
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

class AProjectileGruntBomb : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileGruntBomb();

    AProjectileGruntBomb() __asm__("fn_7F185F7C");

    TUINT8 m_aUnk[0x74];
};

TClass *AProjectileGruntBomb::GetClass() const { return &ms_oClass; }
TObject *AProjectileGruntBomb::CreateTObject() { return new AProjectileGruntBomb(); }
TObject *AProjectileGruntBomb::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileGruntBomb(); }
void AProjectileGruntBomb::InitialiseClass() {}
void AProjectileGruntBomb::DeinitialiseClass() {}
TClass AProjectileGruntBomb::ms_oClass("AProjectileGruntBomb", &AProjectile::ms_oClass, AProjectileGruntBomb::CreateTObject, AProjectileGruntBomb::CreateTObjectInPlace,
                       AProjectileGruntBomb::InitialiseClass, AProjectileGruntBomb::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileGruntBomb), 16);
