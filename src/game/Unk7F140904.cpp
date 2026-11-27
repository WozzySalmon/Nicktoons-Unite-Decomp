// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropDoorManual: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropDoorToggle {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropDoorManual : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropDoorManual();

    APropDoorManual() __asm__("fn_7F14099C");

    TUINT8 m_aUnk[0x184];
};

TClass *APropDoorManual::GetClass() const { return &ms_oClass; }
TObject *APropDoorManual::CreateTObject() { return new APropDoorManual(); }
TObject *APropDoorManual::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropDoorManual(); }
void APropDoorManual::InitialiseClass() {}
void APropDoorManual::DeinitialiseClass() {}
TClass APropDoorManual::ms_oClass("APropDoorManual", &APropDoorToggle::ms_oClass, APropDoorManual::CreateTObject, APropDoorManual::CreateTObjectInPlace,
                       APropDoorManual::InitialiseClass, APropDoorManual::DeinitialiseClass, 0x10000,
                       sizeof(APropDoorManual), 16);
