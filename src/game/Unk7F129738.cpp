// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropEndLevel: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropStatic {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropEndLevel : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropEndLevel();

    APropEndLevel() __asm__("fn_7F12AE44");

    TUINT8 m_aUnk[0x104];
};

TClass *APropEndLevel::GetClass() const { return &ms_oClass; }
TObject *APropEndLevel::CreateTObject() { return new APropEndLevel(); }
TObject *APropEndLevel::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropEndLevel(); }
void APropEndLevel::InitialiseClass() {}
void APropEndLevel::DeinitialiseClass() {}
TClass APropEndLevel::ms_oClass("APropEndLevel", &AWorldPropStatic::ms_oClass, APropEndLevel::CreateTObject, APropEndLevel::CreateTObjectInPlace,
                       APropEndLevel::InitialiseClass, APropEndLevel::DeinitialiseClass, 0x10000,
                       sizeof(APropEndLevel), 16);
