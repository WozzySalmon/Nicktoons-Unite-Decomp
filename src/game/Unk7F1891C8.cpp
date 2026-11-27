// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileRemedy: the TClass object, GetClass, the functions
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

class AProjectileRemedy : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileRemedy();

    AProjectileRemedy() __asm__("fn_7F189260");

    TUINT8 m_aUnk[0x54];
};

TClass *AProjectileRemedy::GetClass() const { return &ms_oClass; }
TObject *AProjectileRemedy::CreateTObject() { return new AProjectileRemedy(); }
TObject *AProjectileRemedy::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileRemedy(); }
void AProjectileRemedy::InitialiseClass() {}
void AProjectileRemedy::DeinitialiseClass() {}
TClass AProjectileRemedy::ms_oClass("AProjectileRemedy", &AProjectile::ms_oClass, AProjectileRemedy::CreateTObject, AProjectileRemedy::CreateTObjectInPlace,
                       AProjectileRemedy::InitialiseClass, AProjectileRemedy::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileRemedy), 16);
