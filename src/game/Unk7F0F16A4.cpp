// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVladBehaviour: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemyBehaviour {
public:
    static TClass ms_oClass;
};

class AVladBehaviour {
    TDECLARE_CLASS();

public:
    AVladBehaviour() __asm__("fn_7F0F1714");

    TUINT8 m_aUnk[0x11c];
};

TClass *AVladBehaviour::GetClass() const { return &ms_oClass; }
TObject *AVladBehaviour::CreateTObject() { return (TObject *)new AVladBehaviour(); }
TObject *AVladBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVladBehaviour(); }
void AVladBehaviour::InitialiseClass() {}
void AVladBehaviour::DeinitialiseClass() {}
TClass AVladBehaviour::ms_oClass("AVladBehaviour", &AEnemyBehaviour::ms_oClass, AVladBehaviour::CreateTObject, AVladBehaviour::CreateTObjectInPlace,
                       AVladBehaviour::InitialiseClass, AVladBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AVladBehaviour), 16);
