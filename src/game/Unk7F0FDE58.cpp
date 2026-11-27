// Stub written by tools/gen_class_stubs.py: only the registration of
// class AMiniFleabotBehaviour: the TClass object, GetClass, the functions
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

class AMiniFleabotBehaviour {
    TDECLARE_CLASS();

public:
    AMiniFleabotBehaviour() __asm__("fn_7F0FDEC0");

    TUINT8 m_aUnk[0x12c];
};

TClass *AMiniFleabotBehaviour::GetClass() const { return &ms_oClass; }
TObject *AMiniFleabotBehaviour::CreateTObject() { return (TObject *)new AMiniFleabotBehaviour(); }
TObject *AMiniFleabotBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AMiniFleabotBehaviour(); }
TClass AMiniFleabotBehaviour::ms_oClass("AMiniFleabotBehaviour", &AEnemyBehaviour::ms_oClass, AMiniFleabotBehaviour::CreateTObject, AMiniFleabotBehaviour::CreateTObjectInPlace,
                       AMiniFleabotBehaviour::InitialiseClass, AMiniFleabotBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AMiniFleabotBehaviour), 16);
