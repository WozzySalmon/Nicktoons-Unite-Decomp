// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectilePocketPoofer: the TClass object, GetClass, the functions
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

class AProjectilePocketPoofer : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectilePocketPoofer();

    AProjectilePocketPoofer() __asm__("fn_7F186DA8");

    TUINT8 m_aUnk[0x54];
};

TClass *AProjectilePocketPoofer::GetClass() const { return &ms_oClass; }
TObject *AProjectilePocketPoofer::CreateTObject() { return new AProjectilePocketPoofer(); }
TObject *AProjectilePocketPoofer::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectilePocketPoofer(); }
void AProjectilePocketPoofer::InitialiseClass() {}
void AProjectilePocketPoofer::DeinitialiseClass() {}
TClass AProjectilePocketPoofer::ms_oClass("AProjectilePocketPoofer", &AProjectile::ms_oClass, AProjectilePocketPoofer::CreateTObject, AProjectilePocketPoofer::CreateTObjectInPlace,
                       AProjectilePocketPoofer::InitialiseClass, AProjectilePocketPoofer::DeinitialiseClass, 0x10000,
                       sizeof(AProjectilePocketPoofer), 16);
