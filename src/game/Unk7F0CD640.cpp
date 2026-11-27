// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASyndicateGruntW: the TClass object, GetClass, the functions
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

class ASyndicateGruntW : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ASyndicateGruntW();

    ASyndicateGruntW(TINT a_iUnk = 0) __asm__("fn_7F0CD6E0");

    TUINT8 m_aUnk[0x414];
};

TClass *ASyndicateGruntW::GetClass() const { return &ms_oClass; }
TObject *ASyndicateGruntW::CreateTObject() { return new ASyndicateGruntW(); }
TObject *ASyndicateGruntW::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASyndicateGruntW(); }
void ASyndicateGruntW::InitialiseClass() {}
void ASyndicateGruntW::DeinitialiseClass() {}
TClass ASyndicateGruntW::ms_oClass("ASyndicateGruntW", &ASyndicateGrunt::ms_oClass, ASyndicateGruntW::CreateTObject, ASyndicateGruntW::CreateTObjectInPlace,
                       ASyndicateGruntW::InitialiseClass, ASyndicateGruntW::DeinitialiseClass, 0x10000,
                       sizeof(ASyndicateGruntW), 16);
