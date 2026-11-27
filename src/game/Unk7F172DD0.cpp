// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileVlad: the TClass object, GetClass, the functions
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

class AProjectileVlad : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileVlad();

    AProjectileVlad() __asm__("fn_7F172E68");

    TUINT8 m_aUnk[0x84];
};

TClass *AProjectileVlad::GetClass() const { return &ms_oClass; }
TObject *AProjectileVlad::CreateTObject() { return new AProjectileVlad(); }
TObject *AProjectileVlad::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileVlad(); }
void AProjectileVlad::InitialiseClass() {}
void AProjectileVlad::DeinitialiseClass() {}
TClass AProjectileVlad::ms_oClass("AProjectileVlad", &AProjectile::ms_oClass, AProjectileVlad::CreateTObject, AProjectileVlad::CreateTObjectInPlace,
                       AProjectileVlad::InitialiseClass, AProjectileVlad::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileVlad), 16);
