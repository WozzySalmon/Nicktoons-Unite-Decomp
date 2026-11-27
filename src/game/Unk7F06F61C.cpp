// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACameraCollisionEdge: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ACameraCollisionEdge {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x14];
};

TClass *ACameraCollisionEdge::GetClass() const { return &ms_oClass; }
void ACameraCollisionEdge::DeinitialiseClass() {}
TClass ACameraCollisionEdge::ms_oClass("ACameraCollisionEdge", &TObject::ms_oClass, ACameraCollisionEdge::CreateTObject, ACameraCollisionEdge::CreateTObjectInPlace,
                       ACameraCollisionEdge::InitialiseClass, ACameraCollisionEdge::DeinitialiseClass, 0x10000,
                       sizeof(ACameraCollisionEdge), 4);
