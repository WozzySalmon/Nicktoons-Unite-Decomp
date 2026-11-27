// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTutorial: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropAnimated {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropTutorial : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropTutorial();

    APropTutorial() __asm__("fn_7F13A4A4");

    TUINT8 m_aUnk[0x214];
};

TClass *APropTutorial::GetClass() const { return &ms_oClass; }
TObject *APropTutorial::CreateTObject() { return new APropTutorial(); }
TObject *APropTutorial::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropTutorial(); }
void APropTutorial::InitialiseClass() {}
void APropTutorial::DeinitialiseClass() {}
TClass APropTutorial::ms_oClass("APropTutorial", &AWorldPropAnimated::ms_oClass, APropTutorial::CreateTObject, APropTutorial::CreateTObjectInPlace,
                       APropTutorial::InitialiseClass, APropTutorial::DeinitialiseClass, 0x10000,
                       sizeof(APropTutorial), 16);
