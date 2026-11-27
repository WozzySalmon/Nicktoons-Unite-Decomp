// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIFrameComponent: the TClass object, GetClass and the functions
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

class TGUIFrameComponent {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x160];
};

TClass *TGUIFrameComponent::GetClass() const { return &ms_oClass; }
TClass TGUIFrameComponent::ms_oClass("TGUIFrameComponent", &TGUIComponent::ms_oClass, TGUIFrameComponent::CreateTObject, TGUIFrameComponent::CreateTObjectInPlace,
                       TGUIFrameComponent::InitialiseClass, TGUIFrameComponent::DeinitialiseClass, 0x10000,
                       sizeof(TGUIFrameComponent), 4);
