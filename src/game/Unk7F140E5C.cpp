// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropDoorTrigger: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropDoor {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropDoorTrigger : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropDoorTrigger();

    APropDoorTrigger() __asm__("fn_7F140EF4");

    TUINT8 m_aUnk[0x194];
};

TClass *APropDoorTrigger::GetClass() const { return &ms_oClass; }
TObject *APropDoorTrigger::CreateTObject() { return new APropDoorTrigger(); }
TObject *APropDoorTrigger::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropDoorTrigger(); }
void APropDoorTrigger::InitialiseClass() {}
void APropDoorTrigger::DeinitialiseClass() {}
TClass APropDoorTrigger::ms_oClass("APropDoorTrigger", &APropDoor::ms_oClass, APropDoorTrigger::CreateTObject, APropDoorTrigger::CreateTObjectInPlace,
                       APropDoorTrigger::InitialiseClass, APropDoorTrigger::DeinitialiseClass, 0x10000,
                       sizeof(APropDoorTrigger), 16);
