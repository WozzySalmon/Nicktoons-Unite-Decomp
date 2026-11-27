// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCurvePlatform: the TClass object, GetClass, the functions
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

class APropCurvePlatform : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropCurvePlatform();

    APropCurvePlatform() __asm__("fn_7F14C880");

    TUINT8 m_aUnk[0x264];
};

TClass *APropCurvePlatform::GetClass() const { return &ms_oClass; }
TObject *APropCurvePlatform::CreateTObject() { return new APropCurvePlatform(); }
TObject *APropCurvePlatform::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropCurvePlatform(); }
void APropCurvePlatform::InitialiseClass() {}
void APropCurvePlatform::DeinitialiseClass() {}
TClass APropCurvePlatform::ms_oClass("APropCurvePlatform", &APropPlatform::ms_oClass, APropCurvePlatform::CreateTObject, APropCurvePlatform::CreateTObjectInPlace,
                       APropCurvePlatform::InitialiseClass, APropCurvePlatform::DeinitialiseClass, 0x10000,
                       sizeof(APropCurvePlatform), 16);
