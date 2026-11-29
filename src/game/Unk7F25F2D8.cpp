// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIActionMap: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
// The unit starts at GetClass (0x7F25F2D8): the 13 functions before it
// (game/Unk7F25E5D8.cpp) are OPCODE's AABB tree, third-party code kept as
// the original's bytes.
#include <new>
#include "toshi/TObject.h"

class TGUIActionMap {
    TDECLARE_CLASS();

public:
    TGUIActionMap() __asm__("fn_7F25F348");

    TUINT8 m_aUnk[0x90];
};

TClass *TGUIActionMap::GetClass() const { return &ms_oClass; }
TObject *TGUIActionMap::CreateTObject() { return (TObject *)new TGUIActionMap(); }
TObject *TGUIActionMap::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TGUIActionMap(); }
void TGUIActionMap::InitialiseClass() {}
void TGUIActionMap::DeinitialiseClass() {}
TClass TGUIActionMap::ms_oClass("TGUIActionMap", &TObject::ms_oClass, TGUIActionMap::CreateTObject, TGUIActionMap::CreateTObjectInPlace,
                       TGUIActionMap::InitialiseClass, TGUIActionMap::DeinitialiseClass, 0x10000,
                       sizeof(TGUIActionMap), 4);
