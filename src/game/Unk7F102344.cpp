// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFleabotBossBehaviour: the TClass object, GetClass, the functions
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

class AFleabotBossBehaviour {
    TDECLARE_CLASS();

public:
    AFleabotBossBehaviour() __asm__("fn_7F1023B4");

    TUINT8 m_aUnk[0x11c];
};

TClass *AFleabotBossBehaviour::GetClass() const { return &ms_oClass; }
TObject *AFleabotBossBehaviour::CreateTObject() { return (TObject *)new AFleabotBossBehaviour(); }
TObject *AFleabotBossBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFleabotBossBehaviour(); }
void AFleabotBossBehaviour::InitialiseClass() {}
void AFleabotBossBehaviour::DeinitialiseClass() {}
TClass AFleabotBossBehaviour::ms_oClass("AFleabotBossBehaviour", &AEnemyBehaviour::ms_oClass, AFleabotBossBehaviour::CreateTObject, AFleabotBossBehaviour::CreateTObjectInPlace,
                       AFleabotBossBehaviour::InitialiseClass, AFleabotBossBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AFleabotBossBehaviour), 16);
