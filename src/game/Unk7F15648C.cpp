// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropLever: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropSwitch {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropLever : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropLever();

    APropLever() __asm__("fn_7F156524");

    TUINT8 m_aUnk[0x184];
};

TClass *APropLever::GetClass() const { return &ms_oClass; }
TObject *APropLever::CreateTObject() { return new APropLever(); }
TObject *APropLever::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropLever(); }
void APropLever::InitialiseClass() {}
void APropLever::DeinitialiseClass() {}
TClass APropLever::ms_oClass("APropLever", &APropSwitch::ms_oClass, APropLever::CreateTObject, APropLever::CreateTObjectInPlace,
                       APropLever::InitialiseClass, APropLever::DeinitialiseClass, 0x10000,
                       sizeof(APropLever), 16);
