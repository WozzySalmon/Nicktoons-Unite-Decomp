// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileDebris: the TClass object, GetClass, the functions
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

class AProjectileDebris : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileDebris();

    AProjectileDebris() __asm__("fn_7F17AF34");

    TUINT8 m_aUnk[0x64];
};

TClass *AProjectileDebris::GetClass() const { return &ms_oClass; }
TObject *AProjectileDebris::CreateTObject() { return new AProjectileDebris(); }
TObject *AProjectileDebris::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileDebris(); }
void AProjectileDebris::InitialiseClass() {}
void AProjectileDebris::DeinitialiseClass() {}
TClass AProjectileDebris::ms_oClass("AProjectileDebris", &AProjectile::ms_oClass, AProjectileDebris::CreateTObject, AProjectileDebris::CreateTObjectInPlace,
                       AProjectileDebris::InitialiseClass, AProjectileDebris::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileDebris), 16);
