// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGhostBehaviour: the TClass object, GetClass, the functions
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

class AGhostBehaviour {
    TDECLARE_CLASS();

public:
    AGhostBehaviour() __asm__("fn_7F0D958C");

    TUINT8 m_aUnk[0x12c];
};

TClass *AGhostBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGhostBehaviour::CreateTObject() { return (TObject *)new AGhostBehaviour(); }
TObject *AGhostBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGhostBehaviour(); }
TClass AGhostBehaviour::ms_oClass("AGhostBehaviour", &AEnemyBehaviour::ms_oClass, AGhostBehaviour::CreateTObject, AGhostBehaviour::CreateTObjectInPlace,
                       AGhostBehaviour::InitialiseClass, AGhostBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AGhostBehaviour), 16);
