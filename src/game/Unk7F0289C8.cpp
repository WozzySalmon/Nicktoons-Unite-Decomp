// Stub written by tools/gen_class_stubs.py: only the registration of
// class AInputMapManager: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AInputMapManager {
    TDECLARE_CLASS();

public:
    AInputMapManager() __asm__("fn_7F028A38");

    TUINT8 m_aUnk[0xf8];
};

TClass *AInputMapManager::GetClass() const { return &ms_oClass; }
TObject *AInputMapManager::CreateTObject() { return (TObject *)new AInputMapManager(); }
TObject *AInputMapManager::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInputMapManager(); }
void AInputMapManager::InitialiseClass() {}
void AInputMapManager::DeinitialiseClass() {}
TClass AInputMapManager::ms_oClass("AInputMapManager", &TObject::ms_oClass, AInputMapManager::CreateTObject, AInputMapManager::CreateTObjectInPlace,
                       AInputMapManager::InitialiseClass, AInputMapManager::DeinitialiseClass, 0x10000,
                       sizeof(AInputMapManager), 4);
