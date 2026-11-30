// Stub written by tools/gen_class_stubs.py: only the registration of
// class AKeyFrameLibraryManager: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
// The unit starts at GetClass (0x7F052BAC): the 49 functions before it
// (game/Unk7F051598.cpp, another source file) are still the original's
// bytes.
#include <new>
#include "toshi/TObject.h"

class AKeyFrameLibraryManager {
    TDECLARE_CLASS();

public:
    AKeyFrameLibraryManager() __asm__("fn_7F052C1C");

    TUINT8 m_aUnk[0x34];
};

TClass *AKeyFrameLibraryManager::GetClass() const { return &ms_oClass; }
TObject *AKeyFrameLibraryManager::CreateTObject() { return (TObject *)new AKeyFrameLibraryManager(); }
TObject *AKeyFrameLibraryManager::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AKeyFrameLibraryManager(); }
void AKeyFrameLibraryManager::InitialiseClass() {}
void AKeyFrameLibraryManager::DeinitialiseClass() {}
TClass AKeyFrameLibraryManager::ms_oClass("AKeyFrameLibraryManager", &TObject::ms_oClass, AKeyFrameLibraryManager::CreateTObject, AKeyFrameLibraryManager::CreateTObjectInPlace,
                       AKeyFrameLibraryManager::InitialiseClass, AKeyFrameLibraryManager::DeinitialiseClass, 0x10000,
                       sizeof(AKeyFrameLibraryManager), 4);
