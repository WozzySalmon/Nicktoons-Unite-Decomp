// Stub written by tools/gen_class_stubs.py: only the registration of
// class AMultiViewportManager: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AMultiViewportManager {
    TDECLARE_CLASS();

public:
    AMultiViewportManager() __asm__("fn_7F055154");

    TUINT8 m_aUnk[0x70];
};

TClass *AMultiViewportManager::GetClass() const { return &ms_oClass; }
TObject *AMultiViewportManager::CreateTObject() { return (TObject *)new AMultiViewportManager(); }
TObject *AMultiViewportManager::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AMultiViewportManager(); }
void AMultiViewportManager::InitialiseClass() {}
void AMultiViewportManager::DeinitialiseClass() {}
TClass AMultiViewportManager::ms_oClass("AMultiViewportManager", &TObject::ms_oClass, AMultiViewportManager::CreateTObject, AMultiViewportManager::CreateTObjectInPlace,
                       AMultiViewportManager::InitialiseClass, AMultiViewportManager::DeinitialiseClass, 0x10000,
                       sizeof(AMultiViewportManager), 4);
