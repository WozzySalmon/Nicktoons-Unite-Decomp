// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGoddardISDBehaviour: the TClass object, GetClass, the functions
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

class AGoddardISDBehaviour {
    TDECLARE_CLASS();

public:
    AGoddardISDBehaviour() __asm__("fn_7F0EAB6C");

    TUINT8 m_aUnk[0x11c];
};

TClass *AGoddardISDBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGoddardISDBehaviour::CreateTObject() { return (TObject *)new AGoddardISDBehaviour(); }
TObject *AGoddardISDBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGoddardISDBehaviour(); }
void AGoddardISDBehaviour::InitialiseClass() {}
void AGoddardISDBehaviour::DeinitialiseClass() {}
TClass AGoddardISDBehaviour::ms_oClass("AGoddardISDBehaviour", &AEnemyBehaviour::ms_oClass, AGoddardISDBehaviour::CreateTObject, AGoddardISDBehaviour::CreateTObjectInPlace,
                       AGoddardISDBehaviour::InitialiseClass, AGoddardISDBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AGoddardISDBehaviour), 16);
