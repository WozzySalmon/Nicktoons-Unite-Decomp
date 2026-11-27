// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropDoorTriggerOnce: the TClass object, GetClass, the functions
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

class APropDoorTriggerOnce : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropDoorTriggerOnce();

    APropDoorTriggerOnce() __asm__("fn_7F14137C");

    TUINT8 m_aUnk[0x184];
};

TClass *APropDoorTriggerOnce::GetClass() const { return &ms_oClass; }
TObject *APropDoorTriggerOnce::CreateTObject() { return new APropDoorTriggerOnce(); }
TObject *APropDoorTriggerOnce::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropDoorTriggerOnce(); }
void APropDoorTriggerOnce::InitialiseClass() {}
void APropDoorTriggerOnce::DeinitialiseClass() {}
TClass APropDoorTriggerOnce::ms_oClass("APropDoorTriggerOnce", &APropDoor::ms_oClass, APropDoorTriggerOnce::CreateTObject, APropDoorTriggerOnce::CreateTObjectInPlace,
                       APropDoorTriggerOnce::InitialiseClass, APropDoorTriggerOnce::DeinitialiseClass, 0x10000,
                       sizeof(APropDoorTriggerOnce), 16);
