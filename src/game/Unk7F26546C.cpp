// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIScreen: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIWidget {
public:
    static TClass ms_oClass;
};

class TGUIScreen {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x154];
};

TClass *TGUIScreen::GetClass() const { return &ms_oClass; }
TObject *TGUIScreen::CreateTObject() { return TNULL; }
TObject *TGUIScreen::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
TClass TGUIScreen::ms_oClass("TGUIScreen", &TGUIWidget::ms_oClass, TGUIScreen::CreateTObject, TGUIScreen::CreateTObjectInPlace,
                       TGUIScreen::InitialiseClass, TGUIScreen::DeinitialiseClass, 0x10000,
                       sizeof(TGUIScreen), 1);
