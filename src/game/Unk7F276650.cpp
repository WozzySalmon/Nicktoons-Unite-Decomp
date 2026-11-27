// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIWindow: the TClass object, GetClass and the functions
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

class TGUIWindow {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xac];
};

TClass *TGUIWindow::GetClass() const { return &ms_oClass; }
TObject *TGUIWindow::CreateTObject() { return TNULL; }
TObject *TGUIWindow::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
TClass TGUIWindow::ms_oClass("TGUIWindow", &TGUIWidget::ms_oClass, TGUIWindow::CreateTObject, TGUIWindow::CreateTObjectInPlace,
                       TGUIWindow::InitialiseClass, TGUIWindow::DeinitialiseClass, 0x10000,
                       sizeof(TGUIWindow), 1);
