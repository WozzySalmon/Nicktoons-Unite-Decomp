// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIHorizontalTripletComponent: the TClass object, GetClass and the functions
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

class TGUIHorizontalTripletComponent {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x88];
};

TClass *TGUIHorizontalTripletComponent::GetClass() const { return &ms_oClass; }
TClass TGUIHorizontalTripletComponent::ms_oClass("TGUIHorizontalTripletComponent", &TGUIComponent::ms_oClass, TGUIHorizontalTripletComponent::CreateTObject, TGUIHorizontalTripletComponent::CreateTObjectInPlace,
                       TGUIHorizontalTripletComponent::InitialiseClass, TGUIHorizontalTripletComponent::DeinitialiseClass, 0x10000,
                       sizeof(TGUIHorizontalTripletComponent), 4);
