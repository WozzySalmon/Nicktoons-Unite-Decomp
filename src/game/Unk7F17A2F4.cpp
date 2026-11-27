// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileCleft: the TClass object, GetClass, the functions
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

class AProjectileCleft : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileCleft();

    AProjectileCleft() __asm__("fn_7F17A38C");

    TUINT8 m_aUnk[0x574];
};

TClass *AProjectileCleft::GetClass() const { return &ms_oClass; }
TObject *AProjectileCleft::CreateTObject() { return new AProjectileCleft(); }
TObject *AProjectileCleft::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileCleft(); }
void AProjectileCleft::InitialiseClass() {}
void AProjectileCleft::DeinitialiseClass() {}
TClass AProjectileCleft::ms_oClass("AProjectileCleft", &AProjectile::ms_oClass, AProjectileCleft::CreateTObject, AProjectileCleft::CreateTObjectInPlace,
                       AProjectileCleft::InitialiseClass, AProjectileCleft::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileCleft), 16);
