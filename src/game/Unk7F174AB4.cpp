// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileVladFastAttackMissile: the TClass object, GetClass, the functions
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

class AProjectileVladFastAttackMissile : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileVladFastAttackMissile();

    AProjectileVladFastAttackMissile() __asm__("fn_7F174B4C");

    TUINT8 m_aUnk[0x144];
};

TClass *AProjectileVladFastAttackMissile::GetClass() const { return &ms_oClass; }
TObject *AProjectileVladFastAttackMissile::CreateTObject() { return new AProjectileVladFastAttackMissile(); }
TObject *AProjectileVladFastAttackMissile::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileVladFastAttackMissile(); }
void AProjectileVladFastAttackMissile::InitialiseClass() {}
void AProjectileVladFastAttackMissile::DeinitialiseClass() {}
TClass AProjectileVladFastAttackMissile::ms_oClass("AProjectileVladFastAttackMissile", &AProjectile::ms_oClass, AProjectileVladFastAttackMissile::CreateTObject, AProjectileVladFastAttackMissile::CreateTObjectInPlace,
                       AProjectileVladFastAttackMissile::InitialiseClass, AProjectileVladFastAttackMissile::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileVladFastAttackMissile), 16);
