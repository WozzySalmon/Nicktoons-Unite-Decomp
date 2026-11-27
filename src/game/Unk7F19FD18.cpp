// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorGary: the TClass object, GetClass, the functions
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

class AActorGary : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorGary();

    AActorGary() __asm__("fn_7F19FDB0");

    TUINT8 m_aUnk[0x134];
};

TClass *AActorGary::GetClass() const { return &ms_oClass; }
TObject *AActorGary::CreateTObject() { return new AActorGary(); }
TObject *AActorGary::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorGary(); }
void AActorGary::InitialiseClass() {}
void AActorGary::DeinitialiseClass() {}
TClass AActorGary::ms_oClass("AActorGary", &ANTWorldEntityAnimated::ms_oClass, AActorGary::CreateTObject, AActorGary::CreateTObjectInPlace,
                       AActorGary::InitialiseClass, AActorGary::DeinitialiseClass, 0x10000,
                       sizeof(AActorGary), 16);
