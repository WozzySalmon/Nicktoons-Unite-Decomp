// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropShrinkableWithTrigger: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropShrinkable {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropShrinkableWithTrigger : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropShrinkableWithTrigger();

    APropShrinkableWithTrigger() __asm__("fn_7F16C004");

    TUINT8 m_aUnk[0x184];
};

TClass *APropShrinkableWithTrigger::GetClass() const { return &ms_oClass; }
TObject *APropShrinkableWithTrigger::CreateTObject() { return new APropShrinkableWithTrigger(); }
TObject *APropShrinkableWithTrigger::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropShrinkableWithTrigger(); }
void APropShrinkableWithTrigger::InitialiseClass() {}
void APropShrinkableWithTrigger::DeinitialiseClass() {}
TClass APropShrinkableWithTrigger::ms_oClass("APropShrinkableWithTrigger", &APropShrinkable::ms_oClass, APropShrinkableWithTrigger::CreateTObject, APropShrinkableWithTrigger::CreateTObjectInPlace,
                       APropShrinkableWithTrigger::InitialiseClass, APropShrinkableWithTrigger::DeinitialiseClass, 0x10000,
                       sizeof(APropShrinkableWithTrigger), 16);
