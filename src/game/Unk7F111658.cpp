// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACrockerBehaviour: the TClass object, GetClass, the functions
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

class ACrockerBehaviour {
    TDECLARE_CLASS();

public:
    ACrockerBehaviour() __asm__("fn_7F1116C8");

    TUINT8 m_aUnk[0x13c];
};

TClass *ACrockerBehaviour::GetClass() const { return &ms_oClass; }
TObject *ACrockerBehaviour::CreateTObject() { return (TObject *)new ACrockerBehaviour(); }
TObject *ACrockerBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACrockerBehaviour(); }
void ACrockerBehaviour::InitialiseClass() {}
void ACrockerBehaviour::DeinitialiseClass() {}
TClass ACrockerBehaviour::ms_oClass("ACrockerBehaviour", &AEnemyBehaviour::ms_oClass, ACrockerBehaviour::CreateTObject, ACrockerBehaviour::CreateTObjectInPlace,
                       ACrockerBehaviour::InitialiseClass, ACrockerBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(ACrockerBehaviour), 16);
