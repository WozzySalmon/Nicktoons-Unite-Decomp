// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACrystalFireCrack: the TClass object, GetClass, the functions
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

class ACrystalFireCrack : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ACrystalFireCrack();

    ACrystalFireCrack() __asm__("fn_7F1FB168");

    TUINT8 m_aUnk[0x174];
};

TClass *ACrystalFireCrack::GetClass() const { return &ms_oClass; }
TObject *ACrystalFireCrack::CreateTObject() { return new ACrystalFireCrack(); }
TObject *ACrystalFireCrack::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrystalFireCrack(); }
void ACrystalFireCrack::InitialiseClass() {}
void ACrystalFireCrack::DeinitialiseClass() {}
TClass ACrystalFireCrack::ms_oClass("ACrystalFireCrack", &ACrystal::ms_oClass, ACrystalFireCrack::CreateTObject, ACrystalFireCrack::CreateTObjectInPlace,
                       ACrystalFireCrack::InitialiseClass, ACrystalFireCrack::DeinitialiseClass, 0x10000,
                       sizeof(ACrystalFireCrack), 16);
