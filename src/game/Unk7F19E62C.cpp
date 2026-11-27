// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorCindy: the TClass object, GetClass, the functions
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

class AActorCindy : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorCindy();

    AActorCindy() __asm__("fn_7F19E6C4");

    TUINT8 m_aUnk[0x134];
};

TClass *AActorCindy::GetClass() const { return &ms_oClass; }
TObject *AActorCindy::CreateTObject() { return new AActorCindy(); }
TObject *AActorCindy::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorCindy(); }
void AActorCindy::InitialiseClass() {}
void AActorCindy::DeinitialiseClass() {}
TClass AActorCindy::ms_oClass("AActorCindy", &ANTWorldEntityAnimated::ms_oClass, AActorCindy::CreateTObject, AActorCindy::CreateTObjectInPlace,
                       AActorCindy::InitialiseClass, AActorCindy::DeinitialiseClass, 0x10000,
                       sizeof(AActorCindy), 16);
