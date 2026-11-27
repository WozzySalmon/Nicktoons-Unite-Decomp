// Stub written by tools/gen_class_stubs.py: only the registration of
// class AMusicTrigger: the TClass object, GetClass, the functions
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

class AMusicTrigger : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AMusicTrigger();

    AMusicTrigger() __asm__("fn_7F1AA4EC");

    TUINT8 m_aUnk[0xf4];
};

TClass *AMusicTrigger::GetClass() const { return &ms_oClass; }
TObject *AMusicTrigger::CreateTObject() { return new AMusicTrigger(); }
TObject *AMusicTrigger::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AMusicTrigger(); }
void AMusicTrigger::InitialiseClass() {}
void AMusicTrigger::DeinitialiseClass() {}
TClass AMusicTrigger::ms_oClass("AMusicTrigger", &APropTrigger::ms_oClass, AMusicTrigger::CreateTObject, AMusicTrigger::CreateTObjectInPlace,
                       AMusicTrigger::InitialiseClass, AMusicTrigger::DeinitialiseClass, 0x0,
                       sizeof(AMusicTrigger), 16);
