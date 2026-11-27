// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGhostRatBehaviour: the TClass object, GetClass, the functions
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

class AGhostRatBehaviour {
    TDECLARE_CLASS();

public:
    AGhostRatBehaviour() __asm__("fn_7F0F8250");

    TUINT8 m_aUnk[0x11c];
};

TClass *AGhostRatBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGhostRatBehaviour::CreateTObject() { return (TObject *)new AGhostRatBehaviour(); }
TObject *AGhostRatBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGhostRatBehaviour(); }
void AGhostRatBehaviour::InitialiseClass() {}
void AGhostRatBehaviour::DeinitialiseClass() {}
TClass AGhostRatBehaviour::ms_oClass("AGhostRatBehaviour", &AEnemyBehaviour::ms_oClass, AGhostRatBehaviour::CreateTObject, AGhostRatBehaviour::CreateTObjectInPlace,
                       AGhostRatBehaviour::InitialiseClass, AGhostRatBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AGhostRatBehaviour), 16);
