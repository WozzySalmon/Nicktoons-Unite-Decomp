// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTriggerReverb: the TClass object, GetClass, the functions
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

class APropTriggerReverb : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropTriggerReverb();

    APropTriggerReverb() __asm__("fn_7F1549FC");

    TUINT8 m_aUnk[0xe4];
};

TClass *APropTriggerReverb::GetClass() const { return &ms_oClass; }
TObject *APropTriggerReverb::CreateTObject() { return new APropTriggerReverb(); }
TObject *APropTriggerReverb::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropTriggerReverb(); }
void APropTriggerReverb::InitialiseClass() {}
void APropTriggerReverb::DeinitialiseClass() {}
TClass APropTriggerReverb::ms_oClass("APropTriggerReverb", &APropTrigger::ms_oClass, APropTriggerReverb::CreateTObject, APropTriggerReverb::CreateTObjectInPlace,
                       APropTriggerReverb::InitialiseClass, APropTriggerReverb::DeinitialiseClass, 0x10000,
                       sizeof(APropTriggerReverb), 16);
