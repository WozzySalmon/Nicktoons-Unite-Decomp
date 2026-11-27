// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileWaterSpray: the TClass object, GetClass, the functions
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

class AProjectileWaterSpray : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileWaterSpray();

    AProjectileWaterSpray() __asm__("fn_7F18A4FC");

    TUINT8 m_aUnk[0x64];
};

TClass *AProjectileWaterSpray::GetClass() const { return &ms_oClass; }
TObject *AProjectileWaterSpray::CreateTObject() { return new AProjectileWaterSpray(); }
TObject *AProjectileWaterSpray::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileWaterSpray(); }
void AProjectileWaterSpray::InitialiseClass() {}
void AProjectileWaterSpray::DeinitialiseClass() {}
TClass AProjectileWaterSpray::ms_oClass("AProjectileWaterSpray", &AProjectile::ms_oClass, AProjectileWaterSpray::CreateTObject, AProjectileWaterSpray::CreateTObjectInPlace,
                       AProjectileWaterSpray::InitialiseClass, AProjectileWaterSpray::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileWaterSpray), 16);
