// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIIconComponent: the TClass object, GetClass and the functions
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

class TGUIIconComponent {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x40];
};

TClass *TGUIIconComponent::GetClass() const { return &ms_oClass; }
TClass TGUIIconComponent::ms_oClass("TGUIIconComponent", &TGUIComponent::ms_oClass, TGUIIconComponent::CreateTObject, TGUIIconComponent::CreateTObjectInPlace,
                       TGUIIconComponent::InitialiseClass, TGUIIconComponent::DeinitialiseClass, 0x10000,
                       sizeof(TGUIIconComponent), 4);
