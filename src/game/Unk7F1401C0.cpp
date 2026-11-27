// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropDoorHold: the TClass object, GetClass, the functions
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

class APropDoorHold : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropDoorHold();

    APropDoorHold() __asm__("fn_7F140258");

    TUINT8 m_aUnk[0x1a4];
};

TClass *APropDoorHold::GetClass() const { return &ms_oClass; }
TObject *APropDoorHold::CreateTObject() { return new APropDoorHold(); }
TObject *APropDoorHold::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropDoorHold(); }
void APropDoorHold::InitialiseClass() {}
void APropDoorHold::DeinitialiseClass() {}
TClass APropDoorHold::ms_oClass("APropDoorHold", &APropDoor::ms_oClass, APropDoorHold::CreateTObject, APropDoorHold::CreateTObjectInPlace,
                       APropDoorHold::InitialiseClass, APropDoorHold::DeinitialiseClass, 0x10000,
                       sizeof(APropDoorHold), 16);
