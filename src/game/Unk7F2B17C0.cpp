// Stub written by tools/gen_class_stubs.py: only the registration of
// class TScene: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TResource {
public:
    static TClass ms_oClass;
};

class TScene {
    TDECLARE_CLASS();

public:
    TScene() __asm__("fn_7F2B1830");

    TUINT8 m_aUnk[0x58c];
};

TClass *TScene::GetClass() const { return &ms_oClass; }
TObject *TScene::CreateTObject() { return (TObject *)new TScene(); }
TObject *TScene::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TScene(); }
void TScene::InitialiseClass() {}
void TScene::DeinitialiseClass() {}
TClass TScene::ms_oClass("TScene", &TResource::ms_oClass, TScene::CreateTObject, TScene::CreateTObjectInPlace,
                       TScene::InitialiseClass, TScene::DeinitialiseClass, 0x10000,
                       sizeof(TScene), 16);
