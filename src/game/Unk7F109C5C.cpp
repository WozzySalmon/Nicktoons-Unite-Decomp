// Stub written by tools/gen_class_stubs.py: only the registration of
// class APlanktonBehaviour: the TClass object, GetClass, the functions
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

class APlanktonBehaviour {
    TDECLARE_CLASS();

public:
    APlanktonBehaviour() __asm__("fn_7F109CCC");

    TUINT8 m_aUnk[0x11c];
};

TClass *APlanktonBehaviour::GetClass() const { return &ms_oClass; }
TObject *APlanktonBehaviour::CreateTObject() { return (TObject *)new APlanktonBehaviour(); }
TObject *APlanktonBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APlanktonBehaviour(); }
void APlanktonBehaviour::InitialiseClass() {}
void APlanktonBehaviour::DeinitialiseClass() {}
TClass APlanktonBehaviour::ms_oClass("APlanktonBehaviour", &AEnemyBehaviour::ms_oClass, APlanktonBehaviour::CreateTObject, APlanktonBehaviour::CreateTObjectInPlace,
                       APlanktonBehaviour::InitialiseClass, APlanktonBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(APlanktonBehaviour), 16);
