// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropAnemone: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropTramp {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropAnemone : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropAnemone();

    APropAnemone() __asm__("fn_7F159CC8");

    TUINT8 m_aUnk[0x194];
};

TClass *APropAnemone::GetClass() const { return &ms_oClass; }
TObject *APropAnemone::CreateTObject() { return new APropAnemone(); }
TObject *APropAnemone::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropAnemone(); }
void APropAnemone::InitialiseClass() {}
void APropAnemone::DeinitialiseClass() {}
TClass APropAnemone::ms_oClass("APropAnemone", &APropTramp::ms_oClass, APropAnemone::CreateTObject, APropAnemone::CreateTObjectInPlace,
                       APropAnemone::InitialiseClass, APropAnemone::DeinitialiseClass, 0x10000,
                       sizeof(APropAnemone), 16);
