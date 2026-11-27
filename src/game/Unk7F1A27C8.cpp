// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorWorld: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntityAnimated {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AActorWorld : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorWorld();

    AActorWorld() __asm__("fn_7F1A2860");

    TUINT8 m_aUnk[0x134];
};

TClass *AActorWorld::GetClass() const { return &ms_oClass; }
TObject *AActorWorld::CreateTObject() { return new AActorWorld(); }
TObject *AActorWorld::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorWorld(); }
void AActorWorld::InitialiseClass() {}
void AActorWorld::DeinitialiseClass() {}
TClass AActorWorld::ms_oClass("AActorWorld", &ANTWorldEntityAnimated::ms_oClass, AActorWorld::CreateTObject, AActorWorld::CreateTObjectInPlace,
                       AActorWorld::InitialiseClass, AActorWorld::DeinitialiseClass, 0x10000,
                       sizeof(AActorWorld), 16);
