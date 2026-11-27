// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropPausedPlatform: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropLift {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropPausedPlatform : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropPausedPlatform();

    APropPausedPlatform() __asm__("fn_7F14E0A0");

    TUINT8 m_aUnk[0x254];
};

TClass *APropPausedPlatform::GetClass() const { return &ms_oClass; }
TObject *APropPausedPlatform::CreateTObject() { return new APropPausedPlatform(); }
TObject *APropPausedPlatform::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropPausedPlatform(); }
void APropPausedPlatform::InitialiseClass() {}
void APropPausedPlatform::DeinitialiseClass() {}
TClass APropPausedPlatform::ms_oClass("APropPausedPlatform", &APropLift::ms_oClass, APropPausedPlatform::CreateTObject, APropPausedPlatform::CreateTObjectInPlace,
                       APropPausedPlatform::InitialiseClass, APropPausedPlatform::DeinitialiseClass, 0x10000,
                       sizeof(APropPausedPlatform), 16);
