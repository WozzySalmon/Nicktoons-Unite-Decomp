// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileCrockerToyBlast: the TClass object, GetClass, the functions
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

class AProjectileCrockerToyBlast : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileCrockerToyBlast();

    AProjectileCrockerToyBlast() __asm__("fn_7F170E14");

    TUINT8 m_aUnk[0xd4];
};

TClass *AProjectileCrockerToyBlast::GetClass() const { return &ms_oClass; }
TObject *AProjectileCrockerToyBlast::CreateTObject() { return new AProjectileCrockerToyBlast(); }
TObject *AProjectileCrockerToyBlast::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileCrockerToyBlast(); }
void AProjectileCrockerToyBlast::InitialiseClass() {}
void AProjectileCrockerToyBlast::DeinitialiseClass() {}
TClass AProjectileCrockerToyBlast::ms_oClass("AProjectileCrockerToyBlast", &AProjectile::ms_oClass, AProjectileCrockerToyBlast::CreateTObject, AProjectileCrockerToyBlast::CreateTObjectInPlace,
                       AProjectileCrockerToyBlast::InitialiseClass, AProjectileCrockerToyBlast::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileCrockerToyBlast), 16);
