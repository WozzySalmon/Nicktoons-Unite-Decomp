// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACrystal: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntityStaticMesh {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class ACrystal : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ACrystal();

    ACrystal() __asm__("fn_7F1F9F60");

    TUINT8 m_aUnk[0x174];
};

TClass *ACrystal::GetClass() const { return &ms_oClass; }
TObject *ACrystal::CreateTObject() { return new ACrystal(); }
TObject *ACrystal::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrystal(); }
void ACrystal::InitialiseClass() {}
void ACrystal::DeinitialiseClass() {}
TClass ACrystal::ms_oClass("ACrystal", &ANTWorldEntityStaticMesh::ms_oClass, ACrystal::CreateTObject, ACrystal::CreateTObjectInPlace,
                       ACrystal::InitialiseClass, ACrystal::DeinitialiseClass, 0x10000,
                       sizeof(ACrystal), 16);
