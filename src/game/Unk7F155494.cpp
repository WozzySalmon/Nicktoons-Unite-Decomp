// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTriggerTogether: the TClass object, GetClass, the functions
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

class APropTriggerTogether : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropTriggerTogether();

    APropTriggerTogether() __asm__("fn_7F15552C");

    TUINT8 m_aUnk[0xf4];
};

TClass *APropTriggerTogether::GetClass() const { return &ms_oClass; }
TObject *APropTriggerTogether::CreateTObject() { return new APropTriggerTogether(); }
TObject *APropTriggerTogether::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropTriggerTogether(); }
void APropTriggerTogether::InitialiseClass() {}
void APropTriggerTogether::DeinitialiseClass() {}
TClass APropTriggerTogether::ms_oClass("APropTriggerTogether", &APropTrigger::ms_oClass, APropTriggerTogether::CreateTObject, APropTriggerTogether::CreateTObjectInPlace,
                       APropTriggerTogether::InitialiseClass, APropTriggerTogether::DeinitialiseClass, 0x10000,
                       sizeof(APropTriggerTogether), 16);
