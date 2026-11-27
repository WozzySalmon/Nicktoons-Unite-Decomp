// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGhostRat: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class AGhostRat : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AGhostRat();

    AGhostRat() __asm__("fn_7F0F7448");

    TUINT8 m_aUnk[0x404];
};

TClass *AGhostRat::GetClass() const { return &ms_oClass; }
TObject *AGhostRat::CreateTObject() { return new AGhostRat(); }
TObject *AGhostRat::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostRat(); }
void AGhostRat::InitialiseClass() {}
void AGhostRat::DeinitialiseClass() {}
TClass AGhostRat::ms_oClass("AGhostRat", &AEnemy::ms_oClass, AGhostRat::CreateTObject, AGhostRat::CreateTObjectInPlace,
                       AGhostRat::InitialiseClass, AGhostRat::DeinitialiseClass, 0x10000,
                       sizeof(AGhostRat), 16);
