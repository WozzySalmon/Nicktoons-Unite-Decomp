// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASyndicateGruntUWMelee: the TClass object, GetClass, the functions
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

class ASyndicateGruntUWMelee : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ASyndicateGruntUWMelee();

    ASyndicateGruntUWMelee() __asm__("fn_7F0CD484");

    TUINT8 m_aUnk[0x414];
};

TClass *ASyndicateGruntUWMelee::GetClass() const { return &ms_oClass; }
TObject *ASyndicateGruntUWMelee::CreateTObject() { return new ASyndicateGruntUWMelee(); }
TObject *ASyndicateGruntUWMelee::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASyndicateGruntUWMelee(); }
void ASyndicateGruntUWMelee::InitialiseClass() {}
void ASyndicateGruntUWMelee::DeinitialiseClass() {}
TClass ASyndicateGruntUWMelee::ms_oClass("ASyndicateGruntUWMelee", &ASyndicateGruntW::ms_oClass, ASyndicateGruntUWMelee::CreateTObject, ASyndicateGruntUWMelee::CreateTObjectInPlace,
                       ASyndicateGruntUWMelee::InitialiseClass, ASyndicateGruntUWMelee::DeinitialiseClass, 0x10000,
                       sizeof(ASyndicateGruntUWMelee), 16);
