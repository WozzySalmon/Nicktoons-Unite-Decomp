// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileFlare: the TClass object, GetClass, the functions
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

class AProjectileFlare : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileFlare();

    AProjectileFlare() __asm__("fn_7F17FA7C");

    TUINT8 m_aUnk[0xc4];
};

TClass *AProjectileFlare::GetClass() const { return &ms_oClass; }
TObject *AProjectileFlare::CreateTObject() { return new AProjectileFlare(); }
TObject *AProjectileFlare::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileFlare(); }
void AProjectileFlare::InitialiseClass() {}
void AProjectileFlare::DeinitialiseClass() {}
TClass AProjectileFlare::ms_oClass("AProjectileFlare", &AProjectile::ms_oClass, AProjectileFlare::CreateTObject, AProjectileFlare::CreateTObjectInPlace,
                       AProjectileFlare::InitialiseClass, AProjectileFlare::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileFlare), 16);
