// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASyndicateGruntBehaviour: the TClass object, GetClass, the functions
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

class ASyndicateGruntBehaviour {
    TDECLARE_CLASS();

public:
    ASyndicateGruntBehaviour() __asm__("fn_7F0CB130");

    TUINT8 m_aUnk[0x12c];
};

TClass *ASyndicateGruntBehaviour::GetClass() const { return &ms_oClass; }
TObject *ASyndicateGruntBehaviour::CreateTObject() { return (TObject *)new ASyndicateGruntBehaviour(); }
TObject *ASyndicateGruntBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASyndicateGruntBehaviour(); }
TClass ASyndicateGruntBehaviour::ms_oClass("ASyndicateGruntBehaviour", &AEnemyBehaviour::ms_oClass, ASyndicateGruntBehaviour::CreateTObject, ASyndicateGruntBehaviour::CreateTObjectInPlace,
                       ASyndicateGruntBehaviour::InitialiseClass, ASyndicateGruntBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(ASyndicateGruntBehaviour), 16);
