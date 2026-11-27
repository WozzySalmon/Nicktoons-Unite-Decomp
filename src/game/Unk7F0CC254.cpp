// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASyndicateGruntBomber: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASyndicateGrunt {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class ASyndicateGruntBomber : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ASyndicateGruntBomber();

    ASyndicateGruntBomber() __asm__("fn_7F0CC2EC");

    TUINT8 m_aUnk[0x404];
};

TClass *ASyndicateGruntBomber::GetClass() const { return &ms_oClass; }
TObject *ASyndicateGruntBomber::CreateTObject() { return new ASyndicateGruntBomber(); }
TObject *ASyndicateGruntBomber::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASyndicateGruntBomber(); }
void ASyndicateGruntBomber::InitialiseClass() {}
void ASyndicateGruntBomber::DeinitialiseClass() {}
TClass ASyndicateGruntBomber::ms_oClass("ASyndicateGruntBomber", &ASyndicateGrunt::ms_oClass, ASyndicateGruntBomber::CreateTObject, ASyndicateGruntBomber::CreateTObjectInPlace,
                       ASyndicateGruntBomber::InitialiseClass, ASyndicateGruntBomber::DeinitialiseClass, 0x10000,
                       sizeof(ASyndicateGruntBomber), 16);
