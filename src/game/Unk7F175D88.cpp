// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectilePlanktonPulseGrenade: the TClass object, GetClass, the functions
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

class AProjectilePlanktonPulseGrenade : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectilePlanktonPulseGrenade();

    AProjectilePlanktonPulseGrenade() __asm__("fn_7F175E20");

    TUINT8 m_aUnk[0x74];
};

TClass *AProjectilePlanktonPulseGrenade::GetClass() const { return &ms_oClass; }
TObject *AProjectilePlanktonPulseGrenade::CreateTObject() { return new AProjectilePlanktonPulseGrenade(); }
TObject *AProjectilePlanktonPulseGrenade::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectilePlanktonPulseGrenade(); }
void AProjectilePlanktonPulseGrenade::InitialiseClass() {}
void AProjectilePlanktonPulseGrenade::DeinitialiseClass() {}
TClass AProjectilePlanktonPulseGrenade::ms_oClass("AProjectilePlanktonPulseGrenade", &AProjectile::ms_oClass, AProjectilePlanktonPulseGrenade::CreateTObject, AProjectilePlanktonPulseGrenade::CreateTObjectInPlace,
                       AProjectilePlanktonPulseGrenade::InitialiseClass, AProjectilePlanktonPulseGrenade::DeinitialiseClass, 0x10000,
                       sizeof(AProjectilePlanktonPulseGrenade), 16);
