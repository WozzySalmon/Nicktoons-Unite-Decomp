// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileGhostWail: the TClass object, GetClass, the functions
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

class AProjectileGhostWail : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileGhostWail();

    AProjectileGhostWail() __asm__("fn_7F185784");

    TUINT8 m_aUnk[0x94];
};

TClass *AProjectileGhostWail::GetClass() const { return &ms_oClass; }
TObject *AProjectileGhostWail::CreateTObject() { return new AProjectileGhostWail(); }
TObject *AProjectileGhostWail::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileGhostWail(); }
void AProjectileGhostWail::InitialiseClass() {}
void AProjectileGhostWail::DeinitialiseClass() {}
TClass AProjectileGhostWail::ms_oClass("AProjectileGhostWail", &AProjectile::ms_oClass, AProjectileGhostWail::CreateTObject, AProjectileGhostWail::CreateTObjectInPlace,
                       AProjectileGhostWail::InitialiseClass, AProjectileGhostWail::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileGhostWail), 16);
