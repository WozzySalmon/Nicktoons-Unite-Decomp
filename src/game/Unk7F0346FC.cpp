// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGUIEffectManager: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TTask {
public:
    static TClass ms_oClass;
};

class AGUIEffectManager {
    TDECLARE_CLASS();

public:
    AGUIEffectManager() __asm__("fn_7F03476C");

    TUINT8 m_aUnk[0x28];
};

TClass *AGUIEffectManager::GetClass() const { return &ms_oClass; }
TObject *AGUIEffectManager::CreateTObject() { return (TObject *)new AGUIEffectManager(); }
TObject *AGUIEffectManager::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGUIEffectManager(); }
void AGUIEffectManager::InitialiseClass() {}
void AGUIEffectManager::DeinitialiseClass() {}
TClass AGUIEffectManager::ms_oClass("AGUIEffectManager", &TTask::ms_oClass, AGUIEffectManager::CreateTObject, AGUIEffectManager::CreateTObjectInPlace,
                       AGUIEffectManager::InitialiseClass, AGUIEffectManager::DeinitialiseClass, 0x10000,
                       sizeof(AGUIEffectManager), 4);
