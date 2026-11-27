// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileFreezeRay: the TClass object, GetClass, the functions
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

class AProjectileFreezeRay : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileFreezeRay();

    AProjectileFreezeRay() __asm__("fn_7F182190");

    TUINT8 m_aUnk[0x474];
};

TClass *AProjectileFreezeRay::GetClass() const { return &ms_oClass; }
TObject *AProjectileFreezeRay::CreateTObject() { return new AProjectileFreezeRay(); }
TObject *AProjectileFreezeRay::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileFreezeRay(); }
void AProjectileFreezeRay::InitialiseClass() {}
void AProjectileFreezeRay::DeinitialiseClass() {}
TClass AProjectileFreezeRay::ms_oClass("AProjectileFreezeRay", &AProjectile::ms_oClass, AProjectileFreezeRay::CreateTObject, AProjectileFreezeRay::CreateTObjectInPlace,
                       AProjectileFreezeRay::InitialiseClass, AProjectileFreezeRay::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileFreezeRay), 16);
