// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJackFentonBehaviour: the TClass object, GetClass, the functions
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

class AJackFentonBehaviour {
    TDECLARE_CLASS();

public:
    AJackFentonBehaviour() __asm__("fn_7F0FA8E4");

    TUINT8 m_aUnk[0x11c];
};

TClass *AJackFentonBehaviour::GetClass() const { return &ms_oClass; }
TObject *AJackFentonBehaviour::CreateTObject() { return (TObject *)new AJackFentonBehaviour(); }
TObject *AJackFentonBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AJackFentonBehaviour(); }
void AJackFentonBehaviour::InitialiseClass() {}
void AJackFentonBehaviour::DeinitialiseClass() {}
TClass AJackFentonBehaviour::ms_oClass("AJackFentonBehaviour", &AEnemyBehaviour::ms_oClass, AJackFentonBehaviour::CreateTObject, AJackFentonBehaviour::CreateTObjectInPlace,
                       AJackFentonBehaviour::InitialiseClass, AJackFentonBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AJackFentonBehaviour), 16);
