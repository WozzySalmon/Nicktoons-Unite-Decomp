// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIStretch5x1Component: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIComponent {
public:
    static TClass ms_oClass;
};

class TGUIStretch5x1Component {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xd0];
};

TClass *TGUIStretch5x1Component::GetClass() const { return &ms_oClass; }
TClass TGUIStretch5x1Component::ms_oClass("TGUIStretch5x1Component", &TGUIComponent::ms_oClass, TGUIStretch5x1Component::CreateTObject, TGUIStretch5x1Component::CreateTObjectInPlace,
                       TGUIStretch5x1Component::InitialiseClass, TGUIStretch5x1Component::DeinitialiseClass, 0x10000,
                       sizeof(TGUIStretch5x1Component), 4);
