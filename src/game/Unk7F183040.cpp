// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileFreezeRayCharged: the TClass object, GetClass, the functions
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

class AProjectileFreezeRayCharged : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileFreezeRayCharged();

    AProjectileFreezeRayCharged() __asm__("fn_7F1830D8");

    TUINT8 m_aUnk[0xd4];
};

TClass *AProjectileFreezeRayCharged::GetClass() const { return &ms_oClass; }
TObject *AProjectileFreezeRayCharged::CreateTObject() { return new AProjectileFreezeRayCharged(); }
TObject *AProjectileFreezeRayCharged::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileFreezeRayCharged(); }
void AProjectileFreezeRayCharged::InitialiseClass() {}
void AProjectileFreezeRayCharged::DeinitialiseClass() {}
TClass AProjectileFreezeRayCharged::ms_oClass("AProjectileFreezeRayCharged", &AProjectile::ms_oClass, AProjectileFreezeRayCharged::CreateTObject, AProjectileFreezeRayCharged::CreateTObjectInPlace,
                       AProjectileFreezeRayCharged::InitialiseClass, AProjectileFreezeRayCharged::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileFreezeRayCharged), 16);
