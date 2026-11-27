// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTriggerAnimation: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropTrigger {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropTriggerAnimation : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropTriggerAnimation();

    APropTriggerAnimation() __asm__("fn_7F15426C");

    TUINT8 m_aUnk[0x114];
};

TClass *APropTriggerAnimation::GetClass() const { return &ms_oClass; }
TObject *APropTriggerAnimation::CreateTObject() { return new APropTriggerAnimation(); }
TObject *APropTriggerAnimation::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropTriggerAnimation(); }
void APropTriggerAnimation::InitialiseClass() {}
void APropTriggerAnimation::DeinitialiseClass() {}
TClass APropTriggerAnimation::ms_oClass("APropTriggerAnimation", &APropTrigger::ms_oClass, APropTriggerAnimation::CreateTObject, APropTriggerAnimation::CreateTObjectInPlace,
                       APropTriggerAnimation::InitialiseClass, APropTriggerAnimation::DeinitialiseClass, 0x0,
                       sizeof(APropTriggerAnimation), 16);
