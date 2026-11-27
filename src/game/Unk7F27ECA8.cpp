// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIStretch1x5Component: the TClass object, GetClass and the functions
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

class TGUIStretch1x5Component {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xd0];
};

TClass *TGUIStretch1x5Component::GetClass() const { return &ms_oClass; }
TClass TGUIStretch1x5Component::ms_oClass("TGUIStretch1x5Component", &TGUIComponent::ms_oClass, TGUIStretch1x5Component::CreateTObject, TGUIStretch1x5Component::CreateTObjectInPlace,
                       TGUIStretch1x5Component::InitialiseClass, TGUIStretch1x5Component::DeinitialiseClass, 0x10000,
                       sizeof(TGUIStretch1x5Component), 4);
