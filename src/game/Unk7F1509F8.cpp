// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSmallBubblePlatform: the TClass object, GetClass, the functions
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

class APropSmallBubblePlatform : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSmallBubblePlatform();

    APropSmallBubblePlatform() __asm__("fn_7F150A90");

    TUINT8 m_aUnk[0x254];
};

TClass *APropSmallBubblePlatform::GetClass() const { return &ms_oClass; }
TObject *APropSmallBubblePlatform::CreateTObject() { return new APropSmallBubblePlatform(); }
TObject *APropSmallBubblePlatform::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSmallBubblePlatform(); }
void APropSmallBubblePlatform::InitialiseClass() {}
void APropSmallBubblePlatform::DeinitialiseClass() {}
TClass APropSmallBubblePlatform::ms_oClass("APropSmallBubblePlatform", &APropPlatform::ms_oClass, APropSmallBubblePlatform::CreateTObject, APropSmallBubblePlatform::CreateTObjectInPlace,
                       APropSmallBubblePlatform::InitialiseClass, APropSmallBubblePlatform::DeinitialiseClass, 0x10000,
                       sizeof(APropSmallBubblePlatform), 16);
