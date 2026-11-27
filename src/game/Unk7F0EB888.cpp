// Stub written by tools/gen_class_stubs.py: only the registration of
// class APhaseSoldier: the TClass object, GetClass, the functions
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

class APhaseSoldier : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APhaseSoldier();

    APhaseSoldier() __asm__("fn_7F0EB920");

    TUINT8 m_aUnk[0x5f4];
};

TClass *APhaseSoldier::GetClass() const { return &ms_oClass; }
TObject *APhaseSoldier::CreateTObject() { return new APhaseSoldier(); }
TObject *APhaseSoldier::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APhaseSoldier(); }
void APhaseSoldier::InitialiseClass() {}
void APhaseSoldier::DeinitialiseClass() {}
TClass APhaseSoldier::ms_oClass("APhaseSoldier", &AEnemy::ms_oClass, APhaseSoldier::CreateTObject, APhaseSoldier::CreateTObjectInPlace,
                       APhaseSoldier::InitialiseClass, APhaseSoldier::DeinitialiseClass, 0x10000,
                       sizeof(APhaseSoldier), 16);
