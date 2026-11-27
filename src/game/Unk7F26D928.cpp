// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIWidget: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIDeserialisable {
public:
    static TClass ms_oClass;
};

class TGUIWidget {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x94];
};

TClass *TGUIWidget::GetClass() const { return &ms_oClass; }
TObject *TGUIWidget::CreateTObject() { return TNULL; }
TObject *TGUIWidget::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
TClass TGUIWidget::ms_oClass("TGUIWidget", &TGUIDeserialisable::ms_oClass, TGUIWidget::CreateTObject, TGUIWidget::CreateTObjectInPlace,
                       TGUIWidget::InitialiseClass, TGUIWidget::DeinitialiseClass, 0x10000,
                       sizeof(TGUIWidget), 1);
