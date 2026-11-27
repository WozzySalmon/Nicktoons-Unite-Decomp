// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileCrockerSpawnGrunt: the TClass object, GetClass, the functions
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

class AProjectileCrockerSpawnGrunt : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileCrockerSpawnGrunt();

    AProjectileCrockerSpawnGrunt() __asm__("fn_7F1703B4");

    TUINT8 m_aUnk[0x94];
};

TClass *AProjectileCrockerSpawnGrunt::GetClass() const { return &ms_oClass; }
TObject *AProjectileCrockerSpawnGrunt::CreateTObject() { return new AProjectileCrockerSpawnGrunt(); }
TObject *AProjectileCrockerSpawnGrunt::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileCrockerSpawnGrunt(); }
void AProjectileCrockerSpawnGrunt::InitialiseClass() {}
void AProjectileCrockerSpawnGrunt::DeinitialiseClass() {}
TClass AProjectileCrockerSpawnGrunt::ms_oClass("AProjectileCrockerSpawnGrunt", &AProjectile::ms_oClass, AProjectileCrockerSpawnGrunt::CreateTObject, AProjectileCrockerSpawnGrunt::CreateTObjectInPlace,
                       AProjectileCrockerSpawnGrunt::InitialiseClass, AProjectileCrockerSpawnGrunt::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileCrockerSpawnGrunt), 16);
