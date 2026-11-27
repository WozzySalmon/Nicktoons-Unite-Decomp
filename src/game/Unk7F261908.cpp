// Stub written by tools/gen_class_stubs.py: only the registration of
// classes TGUIEffectManager, TGUIFunction, TGUIConstantFunction, TGUISineFunction and TGUISawtoothFunction: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIEffectManager : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~TGUIEffectManager();

    TGUIEffectManager() __asm__("fn_7F261C9C");

};

class TGUIFunction : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~TGUIFunction() {};

    TUINT8 m_aUnk[0x10];
};

class TGUIConstantFunction {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x10];
};

class TGUISineFunction {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x10];
};

class TGUISawtoothFunction {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x10];
};

TClass *TGUIEffectManager::GetClass() const { return &ms_oClass; }
TObject *TGUIEffectManager::CreateTObject() { return (TObject *)new TGUIEffectManager(); }
TObject *TGUIEffectManager::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TGUIEffectManager(); }
void TGUIEffectManager::InitialiseClass() {}
void TGUIEffectManager::DeinitialiseClass() {}
TClass TGUIEffectManager::ms_oClass("TGUIEffectManager", &TObject::ms_oClass, TGUIEffectManager::CreateTObject, TGUIEffectManager::CreateTObjectInPlace,
                       TGUIEffectManager::InitialiseClass, TGUIEffectManager::DeinitialiseClass, 0x10000,
                       sizeof(TGUIEffectManager), 4);

TGUIEffectManager::~TGUIEffectManager() {}

TDEFINE_CLASS_NORUNTIME(TGUIFunction, TObject, 0x10000, 1);

TDEFINE_CLASS_EXTERN(TGUIConstantFunction, TGUIFunction, 0x10000, 4);

TDEFINE_CLASS_EXTERN(TGUISineFunction, TGUIFunction, 0x10000, 4);

TDEFINE_CLASS_EXTERN(TGUISawtoothFunction, TGUIFunction, 0x10000, 4);
