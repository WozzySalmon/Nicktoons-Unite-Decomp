// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACrystalFire: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ACrystal {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class ACrystalFire : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ACrystalFire();

    ACrystalFire() __asm__("fn_7F1FAA08");

    TUINT8 m_aUnk[0x1c4];
};

TClass *ACrystalFire::GetClass() const { return &ms_oClass; }
TObject *ACrystalFire::CreateTObject() { return new ACrystalFire(); }
TObject *ACrystalFire::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrystalFire(); }
void ACrystalFire::InitialiseClass() {}
void ACrystalFire::DeinitialiseClass() {}
TClass ACrystalFire::ms_oClass("ACrystalFire", &ACrystal::ms_oClass, ACrystalFire::CreateTObject, ACrystalFire::CreateTObjectInPlace,
                       ACrystalFire::InitialiseClass, ACrystalFire::DeinitialiseClass, 0x10000,
                       sizeof(ACrystalFire), 16);
