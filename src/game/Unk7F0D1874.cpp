// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADoomsdayTrooperBehaviour: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemyBehaviour {
public:
    static TClass ms_oClass;
};

class ADoomsdayTrooperBehaviour {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x12c];
};

TClass *ADoomsdayTrooperBehaviour::GetClass() const { return &ms_oClass; }
TClass ADoomsdayTrooperBehaviour::ms_oClass("ADoomsdayTrooperBehaviour", &AEnemyBehaviour::ms_oClass, ADoomsdayTrooperBehaviour::CreateTObject, ADoomsdayTrooperBehaviour::CreateTObjectInPlace,
                       ADoomsdayTrooperBehaviour::InitialiseClass, ADoomsdayTrooperBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(ADoomsdayTrooperBehaviour), 16);
