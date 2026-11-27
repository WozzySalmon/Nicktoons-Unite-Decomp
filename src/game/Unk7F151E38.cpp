// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropMiniGameTrigger: the TClass object, GetClass, the functions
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

class APropMiniGameTrigger : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropMiniGameTrigger();

    APropMiniGameTrigger() __asm__("fn_7F151ED0");

    TUINT8 m_aUnk[0xf4];
};

TClass *APropMiniGameTrigger::GetClass() const { return &ms_oClass; }
TObject *APropMiniGameTrigger::CreateTObject() { return new APropMiniGameTrigger(); }
TObject *APropMiniGameTrigger::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropMiniGameTrigger(); }
void APropMiniGameTrigger::InitialiseClass() {}
void APropMiniGameTrigger::DeinitialiseClass() {}
TClass APropMiniGameTrigger::ms_oClass("APropMiniGameTrigger", &APropTrigger::ms_oClass, APropMiniGameTrigger::CreateTObject, APropMiniGameTrigger::CreateTObjectInPlace,
                       APropMiniGameTrigger::InitialiseClass, APropMiniGameTrigger::DeinitialiseClass, 0x10000,
                       sizeof(APropMiniGameTrigger), 16);
