// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACrystalCentre: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ACrystalIce {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class ACrystalCentre : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ACrystalCentre();

    ACrystalCentre() __asm__("fn_7F1FA440");

    TUINT8 m_aUnk[0x1d4];
};

TClass *ACrystalCentre::GetClass() const { return &ms_oClass; }
TObject *ACrystalCentre::CreateTObject() { return new ACrystalCentre(); }
TObject *ACrystalCentre::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrystalCentre(); }
void ACrystalCentre::InitialiseClass() {}
void ACrystalCentre::DeinitialiseClass() {}
TClass ACrystalCentre::ms_oClass("ACrystalCentre", &ACrystalIce::ms_oClass, ACrystalCentre::CreateTObject, ACrystalCentre::CreateTObjectInPlace,
                       ACrystalCentre::InitialiseClass, ACrystalCentre::DeinitialiseClass, 0x10000,
                       sizeof(ACrystalCentre), 16);
