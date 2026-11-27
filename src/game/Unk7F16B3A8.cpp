// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropShrinkable: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropStatic {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropShrinkable : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropShrinkable();

    APropShrinkable() __asm__("fn_7F16B440");

    TUINT8 m_aUnk[0x174];
};

TClass *APropShrinkable::GetClass() const { return &ms_oClass; }
TObject *APropShrinkable::CreateTObject() { return new APropShrinkable(); }
TObject *APropShrinkable::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropShrinkable(); }
void APropShrinkable::InitialiseClass() {}
void APropShrinkable::DeinitialiseClass() {}
TClass APropShrinkable::ms_oClass("APropShrinkable", &AWorldPropStatic::ms_oClass, APropShrinkable::CreateTObject, APropShrinkable::CreateTObjectInPlace,
                       APropShrinkable::InitialiseClass, APropShrinkable::DeinitialiseClass, 0x10000,
                       sizeof(APropShrinkable), 16);
