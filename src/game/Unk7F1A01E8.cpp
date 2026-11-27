// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorHarvesterSuck: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AActor {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AActorHarvesterSuck : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorHarvesterSuck();

    AActorHarvesterSuck() __asm__("fn_7F1A0280");

    TUINT8 m_aUnk[0x1f4];
};

TClass *AActorHarvesterSuck::GetClass() const { return &ms_oClass; }
TObject *AActorHarvesterSuck::CreateTObject() { return new AActorHarvesterSuck(); }
TObject *AActorHarvesterSuck::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorHarvesterSuck(); }
void AActorHarvesterSuck::InitialiseClass() {}
void AActorHarvesterSuck::DeinitialiseClass() {}
TClass AActorHarvesterSuck::ms_oClass("AActorHarvesterSuck", &AActor::ms_oClass, AActorHarvesterSuck::CreateTObject, AActorHarvesterSuck::CreateTObjectInPlace,
                       AActorHarvesterSuck::InitialiseClass, AActorHarvesterSuck::DeinitialiseClass, 0x10000,
                       sizeof(AActorHarvesterSuck), 16);
