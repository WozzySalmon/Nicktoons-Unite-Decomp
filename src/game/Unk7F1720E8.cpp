// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileFleabotBossBomb: the TClass object, GetClass, the functions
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

class AProjectileFleabotBossBomb : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileFleabotBossBomb();

    AProjectileFleabotBossBomb() __asm__("fn_7F172180");

    TUINT8 m_aUnk[0x64];
};

TClass *AProjectileFleabotBossBomb::GetClass() const { return &ms_oClass; }
TObject *AProjectileFleabotBossBomb::CreateTObject() { return new AProjectileFleabotBossBomb(); }
TObject *AProjectileFleabotBossBomb::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileFleabotBossBomb(); }
void AProjectileFleabotBossBomb::InitialiseClass() {}
void AProjectileFleabotBossBomb::DeinitialiseClass() {}
TClass AProjectileFleabotBossBomb::ms_oClass("AProjectileFleabotBossBomb", &AProjectile::ms_oClass, AProjectileFleabotBossBomb::CreateTObject, AProjectileFleabotBossBomb::CreateTObjectInPlace,
                       AProjectileFleabotBossBomb::InitialiseClass, AProjectileFleabotBossBomb::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileFleabotBossBomb), 16);
