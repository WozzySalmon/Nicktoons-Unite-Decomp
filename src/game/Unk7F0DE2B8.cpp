// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGhostPirateBehaviour: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGhostBehaviour {
public:
    static TClass ms_oClass;
};

class AGhostPirateBehaviour {
    TDECLARE_CLASS();

public:
    AGhostPirateBehaviour() __asm__("fn_7F0DE328");

    TUINT8 m_aUnk[0x12c];
};

TClass *AGhostPirateBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGhostPirateBehaviour::CreateTObject() { return (TObject *)new AGhostPirateBehaviour(); }
TObject *AGhostPirateBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGhostPirateBehaviour(); }
void AGhostPirateBehaviour::InitialiseClass() {}
void AGhostPirateBehaviour::DeinitialiseClass() {}
TClass AGhostPirateBehaviour::ms_oClass("AGhostPirateBehaviour", &AGhostBehaviour::ms_oClass, AGhostPirateBehaviour::CreateTObject, AGhostPirateBehaviour::CreateTObjectInPlace,
                       AGhostPirateBehaviour::InitialiseClass, AGhostPirateBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AGhostPirateBehaviour), 16);
