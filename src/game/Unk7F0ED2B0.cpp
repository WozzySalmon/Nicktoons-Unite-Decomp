// Stub written by tools/gen_class_stubs.py: only the registration of
// class APhaseSoldierBehaviour: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemyBehaviour {
public:
    static TClass ms_oClass;
};

class APhaseSoldierBehaviour {
    TDECLARE_CLASS();

public:
    APhaseSoldierBehaviour() __asm__("fn_7F0ED320");

    TUINT8 m_aUnk[0x13c];
};

TClass *APhaseSoldierBehaviour::GetClass() const { return &ms_oClass; }
TObject *APhaseSoldierBehaviour::CreateTObject() { return (TObject *)new APhaseSoldierBehaviour(); }
TObject *APhaseSoldierBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APhaseSoldierBehaviour(); }
void APhaseSoldierBehaviour::InitialiseClass() {}
void APhaseSoldierBehaviour::DeinitialiseClass() {}
TClass APhaseSoldierBehaviour::ms_oClass("APhaseSoldierBehaviour", &AEnemyBehaviour::ms_oClass, APhaseSoldierBehaviour::CreateTObject, APhaseSoldierBehaviour::CreateTObjectInPlace,
                       APhaseSoldierBehaviour::InitialiseClass, APhaseSoldierBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(APhaseSoldierBehaviour), 16);
