// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSwitchSlam: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropSwitch {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropSwitchSlam : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSwitchSlam();

    APropSwitchSlam() __asm__("fn_7F158360");

    TUINT8 m_aUnk[0x184];
};

TClass *APropSwitchSlam::GetClass() const { return &ms_oClass; }
TObject *APropSwitchSlam::CreateTObject() { return new APropSwitchSlam(); }
TObject *APropSwitchSlam::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSwitchSlam(); }
void APropSwitchSlam::InitialiseClass() {}
void APropSwitchSlam::DeinitialiseClass() {}
TClass APropSwitchSlam::ms_oClass("APropSwitchSlam", &APropSwitch::ms_oClass, APropSwitchSlam::CreateTObject, APropSwitchSlam::CreateTObjectInPlace,
                       APropSwitchSlam::InitialiseClass, APropSwitchSlam::DeinitialiseClass, 0x10000,
                       sizeof(APropSwitchSlam), 16);
