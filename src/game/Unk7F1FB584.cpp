// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACrystalIce: the TClass object, GetClass, the functions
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

class ACrystalIce : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ACrystalIce();

    ACrystalIce() __asm__("fn_7F1FB61C");

    TUINT8 m_aUnk[0x174];
};

TClass *ACrystalIce::GetClass() const { return &ms_oClass; }
TObject *ACrystalIce::CreateTObject() { return new ACrystalIce(); }
TObject *ACrystalIce::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrystalIce(); }
void ACrystalIce::InitialiseClass() {}
void ACrystalIce::DeinitialiseClass() {}
TClass ACrystalIce::ms_oClass("ACrystalIce", &ACrystal::ms_oClass, ACrystalIce::CreateTObject, ACrystalIce::CreateTObjectInPlace,
                       ACrystalIce::InitialiseClass, ACrystalIce::DeinitialiseClass, 0x10000,
                       sizeof(ACrystalIce), 16);
