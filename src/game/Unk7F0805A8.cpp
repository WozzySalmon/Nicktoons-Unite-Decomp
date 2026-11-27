// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANTEntityManager: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTEntityManager {
    TDECLARE_CLASS();

public:
    ANTEntityManager() __asm__("fn_7F080618");

    TUINT8 m_aUnk[0x20];
};

TClass *ANTEntityManager::GetClass() const { return &ms_oClass; }
TObject *ANTEntityManager::CreateTObject() { return (TObject *)new ANTEntityManager(); }
TObject *ANTEntityManager::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANTEntityManager(); }
void ANTEntityManager::InitialiseClass() {}
void ANTEntityManager::DeinitialiseClass() {}
TClass ANTEntityManager::ms_oClass("ANTEntityManager", &TObject::ms_oClass, ANTEntityManager::CreateTObject, ANTEntityManager::CreateTObjectInPlace,
                       ANTEntityManager::InitialiseClass, ANTEntityManager::DeinitialiseClass, 0x10000,
                       sizeof(ANTEntityManager), 4);
