// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJackFenton: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class AJackFenton : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AJackFenton();

    AJackFenton() __asm__("fn_7F0F8FC0");

    TUINT8 m_aUnk[0x424];
};

TClass *AJackFenton::GetClass() const { return &ms_oClass; }
TObject *AJackFenton::CreateTObject() { return new AJackFenton(); }
TObject *AJackFenton::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJackFenton(); }
void AJackFenton::InitialiseClass() {}
void AJackFenton::DeinitialiseClass() {}
TClass AJackFenton::ms_oClass("AJackFenton", &AEnemy::ms_oClass, AJackFenton::CreateTObject, AJackFenton::CreateTObjectInPlace,
                       AJackFenton::InitialiseClass, AJackFenton::DeinitialiseClass, 0x10000,
                       sizeof(AJackFenton), 16);
