// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileCrockerSeekerMissile: the TClass object, GetClass, the functions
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

class AProjectileCrockerSeekerMissile : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileCrockerSeekerMissile();

    AProjectileCrockerSeekerMissile() __asm__("fn_7F16F9EC");

    TUINT8 m_aUnk[0x64];
};

TClass *AProjectileCrockerSeekerMissile::GetClass() const { return &ms_oClass; }
TObject *AProjectileCrockerSeekerMissile::CreateTObject() { return new AProjectileCrockerSeekerMissile(); }
TObject *AProjectileCrockerSeekerMissile::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileCrockerSeekerMissile(); }
void AProjectileCrockerSeekerMissile::InitialiseClass() {}
void AProjectileCrockerSeekerMissile::DeinitialiseClass() {}
TClass AProjectileCrockerSeekerMissile::ms_oClass("AProjectileCrockerSeekerMissile", &AProjectile::ms_oClass, AProjectileCrockerSeekerMissile::CreateTObject, AProjectileCrockerSeekerMissile::CreateTObjectInPlace,
                       AProjectileCrockerSeekerMissile::InitialiseClass, AProjectileCrockerSeekerMissile::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileCrockerSeekerMissile), 16);
