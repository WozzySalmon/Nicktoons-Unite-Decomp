// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropLift: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropPlatform {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropLift : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropLift();

    APropLift() __asm__("fn_7F14D884");

    TUINT8 m_aUnk[0x254];
};

TClass *APropLift::GetClass() const { return &ms_oClass; }
TObject *APropLift::CreateTObject() { return new APropLift(); }
TObject *APropLift::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropLift(); }
void APropLift::InitialiseClass() {}
void APropLift::DeinitialiseClass() {}
TClass APropLift::ms_oClass("APropLift", &APropPlatform::ms_oClass, APropLift::CreateTObject, APropLift::CreateTObjectInPlace,
                       APropLift::InitialiseClass, APropLift::DeinitialiseClass, 0x10000,
                       sizeof(APropLift), 16);
