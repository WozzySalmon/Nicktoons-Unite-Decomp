// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileFleabotBomb: the TClass object, GetClass, the functions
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

class AProjectileFleabotBomb : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileFleabotBomb();

    AProjectileFleabotBomb() __asm__("fn_7F181504");

    TUINT8 m_aUnk[0x64];
};

TClass *AProjectileFleabotBomb::GetClass() const { return &ms_oClass; }
TObject *AProjectileFleabotBomb::CreateTObject() { return new AProjectileFleabotBomb(); }
TObject *AProjectileFleabotBomb::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileFleabotBomb(); }
void AProjectileFleabotBomb::InitialiseClass() {}
void AProjectileFleabotBomb::DeinitialiseClass() {}
TClass AProjectileFleabotBomb::ms_oClass("AProjectileFleabotBomb", &AProjectile::ms_oClass, AProjectileFleabotBomb::CreateTObject, AProjectileFleabotBomb::CreateTObjectInPlace,
                       AProjectileFleabotBomb::InitialiseClass, AProjectileFleabotBomb::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileFleabotBomb), 16);
