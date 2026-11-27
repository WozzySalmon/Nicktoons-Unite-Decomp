// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileGhostFist: the TClass object, GetClass, the functions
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

class AProjectileGhostFist : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileGhostFist();

    AProjectileGhostFist() __asm__("fn_7F18425C");

    TUINT8 m_aUnk[0xe4];
};

TClass *AProjectileGhostFist::GetClass() const { return &ms_oClass; }
TObject *AProjectileGhostFist::CreateTObject() { return new AProjectileGhostFist(); }
TObject *AProjectileGhostFist::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileGhostFist(); }
void AProjectileGhostFist::InitialiseClass() {}
void AProjectileGhostFist::DeinitialiseClass() {}
TClass AProjectileGhostFist::ms_oClass("AProjectileGhostFist", &AProjectile::ms_oClass, AProjectileGhostFist::CreateTObject, AProjectileGhostFist::CreateTObjectInPlace,
                       AProjectileGhostFist::InitialiseClass, AProjectileGhostFist::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileGhostFist), 16);
