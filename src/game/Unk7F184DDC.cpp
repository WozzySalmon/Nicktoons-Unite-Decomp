// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileGhostRageVortex: the TClass object, GetClass, the functions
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

class AProjectileGhostRageVortex : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileGhostRageVortex();

    AProjectileGhostRageVortex() __asm__("fn_7F184E74");

    TUINT8 m_aUnk[0x64];
};

TClass *AProjectileGhostRageVortex::GetClass() const { return &ms_oClass; }
TObject *AProjectileGhostRageVortex::CreateTObject() { return new AProjectileGhostRageVortex(); }
TObject *AProjectileGhostRageVortex::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileGhostRageVortex(); }
void AProjectileGhostRageVortex::InitialiseClass() {}
void AProjectileGhostRageVortex::DeinitialiseClass() {}
TClass AProjectileGhostRageVortex::ms_oClass("AProjectileGhostRageVortex", &AProjectile::ms_oClass, AProjectileGhostRageVortex::CreateTObject, AProjectileGhostRageVortex::CreateTObjectInPlace,
                       AProjectileGhostRageVortex::InitialiseClass, AProjectileGhostRageVortex::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileGhostRageVortex), 16);
