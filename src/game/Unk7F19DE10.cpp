// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorBoxGhost: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropAnimated {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AActorBoxGhost : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorBoxGhost();

    AActorBoxGhost() __asm__("fn_7F19DEA8");

    TUINT8 m_aUnk[0x164];
};

TClass *AActorBoxGhost::GetClass() const { return &ms_oClass; }
TObject *AActorBoxGhost::CreateTObject() { return new AActorBoxGhost(); }
TObject *AActorBoxGhost::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorBoxGhost(); }
void AActorBoxGhost::InitialiseClass() {}
void AActorBoxGhost::DeinitialiseClass() {}
TClass AActorBoxGhost::ms_oClass("AActorBoxGhost", &AWorldPropAnimated::ms_oClass, AActorBoxGhost::CreateTObject, AActorBoxGhost::CreateTObjectInPlace,
                       AActorBoxGhost::InitialiseClass, AActorBoxGhost::DeinitialiseClass, 0x10000,
                       sizeof(AActorBoxGhost), 16);
