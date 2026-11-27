// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSwitchSlamRepeating: the TClass object, GetClass, the functions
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

class APropSwitchSlamRepeating : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSwitchSlamRepeating();

    APropSwitchSlamRepeating() __asm__("fn_7F1588E8");

    TUINT8 m_aUnk[0x184];
};

TClass *APropSwitchSlamRepeating::GetClass() const { return &ms_oClass; }
TObject *APropSwitchSlamRepeating::CreateTObject() { return new APropSwitchSlamRepeating(); }
TObject *APropSwitchSlamRepeating::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSwitchSlamRepeating(); }
void APropSwitchSlamRepeating::InitialiseClass() {}
void APropSwitchSlamRepeating::DeinitialiseClass() {}
TClass APropSwitchSlamRepeating::ms_oClass("APropSwitchSlamRepeating", &APropSwitch::ms_oClass, APropSwitchSlamRepeating::CreateTObject, APropSwitchSlamRepeating::CreateTObjectInPlace,
                       APropSwitchSlamRepeating::InitialiseClass, APropSwitchSlamRepeating::DeinitialiseClass, 0x10000,
                       sizeof(APropSwitchSlamRepeating), 16);
