// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropShakable: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropAnimated {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropShakable : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropShakable();

    APropShakable() __asm__("fn_7F16A2D0");

    TUINT8 m_aUnk[0x1b4];
};

TClass *APropShakable::GetClass() const { return &ms_oClass; }
TObject *APropShakable::CreateTObject() { return new APropShakable(); }
TObject *APropShakable::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropShakable(); }
void APropShakable::InitialiseClass() {}
void APropShakable::DeinitialiseClass() {}
TClass APropShakable::ms_oClass("APropShakable", &AWorldPropAnimated::ms_oClass, APropShakable::CreateTObject, APropShakable::CreateTObjectInPlace,
                       APropShakable::InitialiseClass, APropShakable::DeinitialiseClass, 0x10000,
                       sizeof(APropShakable), 16);
