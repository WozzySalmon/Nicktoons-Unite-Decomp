// Stub written by tools/gen_class_stubs.py: only the registration of
// class TGUIManager: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIManager {
    TDECLARE_CLASS();

public:
    TGUIManager() __asm__("fn_7F2636B8");

    TUINT8 m_aUnk[0x120];
};

TClass *TGUIManager::GetClass() const { return &ms_oClass; }
TObject *TGUIManager::CreateTObject() { return (TObject *)new TGUIManager(); }
TObject *TGUIManager::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TGUIManager(); }
TClass TGUIManager::ms_oClass("TGUIManager", &TObject::ms_oClass, TGUIManager::CreateTObject, TGUIManager::CreateTObjectInPlace,
                       TGUIManager::InitialiseClass, TGUIManager::DeinitialiseClass, 0x10000,
                       sizeof(TGUIManager), 4);
