// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASyndicateGruntUWBomber: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASyndicateGruntW {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class ASyndicateGruntUWBomber : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ASyndicateGruntUWBomber();

    ASyndicateGruntUWBomber() __asm__("fn_7F0CD230");

    TUINT8 m_aUnk[0x414];
};

TClass *ASyndicateGruntUWBomber::GetClass() const { return &ms_oClass; }
TObject *ASyndicateGruntUWBomber::CreateTObject() { return new ASyndicateGruntUWBomber(); }
TObject *ASyndicateGruntUWBomber::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASyndicateGruntUWBomber(); }
void ASyndicateGruntUWBomber::InitialiseClass() {}
void ASyndicateGruntUWBomber::DeinitialiseClass() {}
TClass ASyndicateGruntUWBomber::ms_oClass("ASyndicateGruntUWBomber", &ASyndicateGruntW::ms_oClass, ASyndicateGruntUWBomber::CreateTObject, ASyndicateGruntUWBomber::CreateTObjectInPlace,
                       ASyndicateGruntUWBomber::InitialiseClass, ASyndicateGruntUWBomber::DeinitialiseClass, 0x10000,
                       sizeof(ASyndicateGruntUWBomber), 16);
