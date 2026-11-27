// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASyndicateGruntMelee: the TClass object, GetClass, the functions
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

class ASyndicateGruntMelee : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ASyndicateGruntMelee();

    ASyndicateGruntMelee() __asm__("fn_7F0CC544");

    TUINT8 m_aUnk[0x404];
};

TClass *ASyndicateGruntMelee::GetClass() const { return &ms_oClass; }
TObject *ASyndicateGruntMelee::CreateTObject() { return new ASyndicateGruntMelee(); }
TObject *ASyndicateGruntMelee::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASyndicateGruntMelee(); }
void ASyndicateGruntMelee::InitialiseClass() {}
void ASyndicateGruntMelee::DeinitialiseClass() {}
TClass ASyndicateGruntMelee::ms_oClass("ASyndicateGruntMelee", &ASyndicateGrunt::ms_oClass, ASyndicateGruntMelee::CreateTObject, ASyndicateGruntMelee::CreateTObjectInPlace,
                       ASyndicateGruntMelee::InitialiseClass, ASyndicateGruntMelee::DeinitialiseClass, 0x10000,
                       sizeof(ASyndicateGruntMelee), 16);
