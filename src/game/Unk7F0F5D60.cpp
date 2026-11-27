// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWalkerBehaviour: the TClass object, GetClass, the functions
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

class AWalkerBehaviour {
    TDECLARE_CLASS();

public:
    AWalkerBehaviour() __asm__("fn_7F0F5DD0");

    TUINT8 m_aUnk[0x12c];
};

TClass *AWalkerBehaviour::GetClass() const { return &ms_oClass; }
TObject *AWalkerBehaviour::CreateTObject() { return (TObject *)new AWalkerBehaviour(); }
TObject *AWalkerBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWalkerBehaviour(); }
void AWalkerBehaviour::InitialiseClass() {}
void AWalkerBehaviour::DeinitialiseClass() {}
TClass AWalkerBehaviour::ms_oClass("AWalkerBehaviour", &AEnemyBehaviour::ms_oClass, AWalkerBehaviour::CreateTObject, AWalkerBehaviour::CreateTObjectInPlace,
                       AWalkerBehaviour::InitialiseClass, AWalkerBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AWalkerBehaviour), 16);
