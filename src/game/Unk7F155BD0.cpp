// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATriggerCounter: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class ATriggerCounter : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ATriggerCounter();

    ATriggerCounter() __asm__("fn_7F155C68");

    TUINT8 m_aUnk[0x3b4];
};

TClass *ATriggerCounter::GetClass() const { return &ms_oClass; }
TObject *ATriggerCounter::CreateTObject() { return new ATriggerCounter(); }
TObject *ATriggerCounter::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ATriggerCounter(); }
void ATriggerCounter::InitialiseClass() {}
void ATriggerCounter::DeinitialiseClass() {}
TClass ATriggerCounter::ms_oClass("ATriggerCounter", &ANTWorldEntity::ms_oClass, ATriggerCounter::CreateTObject, ATriggerCounter::CreateTObjectInPlace,
                       ATriggerCounter::InitialiseClass, ATriggerCounter::DeinitialiseClass, 0x10000,
                       sizeof(ATriggerCounter), 16);
