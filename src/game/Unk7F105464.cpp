// Stub written by tools/gen_class_stubs.py: only the registration of
// class APopperBehaviour: the TClass object, GetClass, the functions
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

class APopperBehaviour {
    TDECLARE_CLASS();

public:
    APopperBehaviour() __asm__("fn_7F1054D4");

    TUINT8 m_aUnk[0x12c];
};

TClass *APopperBehaviour::GetClass() const { return &ms_oClass; }
TObject *APopperBehaviour::CreateTObject() { return (TObject *)new APopperBehaviour(); }
TObject *APopperBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APopperBehaviour(); }
void APopperBehaviour::InitialiseClass() {}
void APopperBehaviour::DeinitialiseClass() {}
TClass APopperBehaviour::ms_oClass("APopperBehaviour", &AEnemyBehaviour::ms_oClass, APopperBehaviour::CreateTObject, APopperBehaviour::CreateTObjectInPlace,
                       APopperBehaviour::InitialiseClass, APopperBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(APopperBehaviour), 16);
