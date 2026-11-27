// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropBomb: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropPickupable {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropBomb : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropBomb();

    APropBomb() __asm__("fn_7F124A9C");

    TUINT8 m_aUnk[0x274];
};

TClass *APropBomb::GetClass() const { return &ms_oClass; }
TObject *APropBomb::CreateTObject() { return new APropBomb(); }
TObject *APropBomb::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropBomb(); }
void APropBomb::InitialiseClass() {}
void APropBomb::DeinitialiseClass() {}
TClass APropBomb::ms_oClass("APropBomb", &APropPickupable::ms_oClass, APropBomb::CreateTObject, APropBomb::CreateTObjectInPlace,
                       APropBomb::InitialiseClass, APropBomb::DeinitialiseClass, 0x10000,
                       sizeof(APropBomb), 16);
