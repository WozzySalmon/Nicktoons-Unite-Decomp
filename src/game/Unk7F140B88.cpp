// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropDoorToggle: the TClass object, GetClass, the functions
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

class APropDoorToggle : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropDoorToggle();

    APropDoorToggle() __asm__("fn_7F140C20");

    TUINT8 m_aUnk[0x184];
};

TClass *APropDoorToggle::GetClass() const { return &ms_oClass; }
TObject *APropDoorToggle::CreateTObject() { return new APropDoorToggle(); }
TObject *APropDoorToggle::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropDoorToggle(); }
void APropDoorToggle::InitialiseClass() {}
void APropDoorToggle::DeinitialiseClass() {}
TClass APropDoorToggle::ms_oClass("APropDoorToggle", &APropDoor::ms_oClass, APropDoorToggle::CreateTObject, APropDoorToggle::CreateTObjectInPlace,
                       APropDoorToggle::InitialiseClass, APropDoorToggle::DeinitialiseClass, 0x10000,
                       sizeof(APropDoorToggle), 16);
