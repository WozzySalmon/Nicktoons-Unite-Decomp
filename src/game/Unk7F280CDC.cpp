// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIVerticalTripletComponent: the TClass object, GetClass and the functions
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

class TGUIVerticalTripletComponent {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x88];
};

TClass *TGUIVerticalTripletComponent::GetClass() const { return &ms_oClass; }
TClass TGUIVerticalTripletComponent::ms_oClass("TGUIVerticalTripletComponent", &TGUIComponent::ms_oClass, TGUIVerticalTripletComponent::CreateTObject, TGUIVerticalTripletComponent::CreateTObjectInPlace,
                       TGUIVerticalTripletComponent::InitialiseClass, TGUIVerticalTripletComponent::DeinitialiseClass, 0x10000,
                       sizeof(TGUIVerticalTripletComponent), 4);
