// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUITextComponent: the TClass object, GetClass and the functions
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

class TGUITextComponent {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x40];
};

TClass *TGUITextComponent::GetClass() const { return &ms_oClass; }
TClass TGUITextComponent::ms_oClass("TGUITextComponent", &TGUIComponent::ms_oClass, TGUITextComponent::CreateTObject, TGUITextComponent::CreateTObjectInPlace,
                       TGUITextComponent::InitialiseClass, TGUITextComponent::DeinitialiseClass, 0x10000,
                       sizeof(TGUITextComponent), 4);
