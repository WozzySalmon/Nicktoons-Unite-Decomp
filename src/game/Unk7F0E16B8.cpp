// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGiantClamBehaviour: the TClass object, GetClass, the functions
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

class AGiantClamBehaviour {
    TDECLARE_CLASS();

public:
    AGiantClamBehaviour() __asm__("fn_7F0E1728");

    TUINT8 m_aUnk[0x11c];
};

TClass *AGiantClamBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGiantClamBehaviour::CreateTObject() { return (TObject *)new AGiantClamBehaviour(); }
TObject *AGiantClamBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGiantClamBehaviour(); }
void AGiantClamBehaviour::InitialiseClass() {}
void AGiantClamBehaviour::DeinitialiseClass() {}
TClass AGiantClamBehaviour::ms_oClass("AGiantClamBehaviour", &AEnemyBehaviour::ms_oClass, AGiantClamBehaviour::CreateTObject, AGiantClamBehaviour::CreateTObjectInPlace,
                       AGiantClamBehaviour::InitialiseClass, AGiantClamBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AGiantClamBehaviour), 16);
