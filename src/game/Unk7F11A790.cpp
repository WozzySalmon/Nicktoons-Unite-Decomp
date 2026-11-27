// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACalamitousBehaviour: the TClass object, GetClass, the functions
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

class ACalamitousBehaviour {
    TDECLARE_CLASS();

public:
    ACalamitousBehaviour() __asm__("fn_7F11A800");

    TUINT8 m_aUnk[0x12c];
};

TClass *ACalamitousBehaviour::GetClass() const { return &ms_oClass; }
TObject *ACalamitousBehaviour::CreateTObject() { return (TObject *)new ACalamitousBehaviour(); }
TObject *ACalamitousBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACalamitousBehaviour(); }
void ACalamitousBehaviour::InitialiseClass() {}
void ACalamitousBehaviour::DeinitialiseClass() {}
TClass ACalamitousBehaviour::ms_oClass("ACalamitousBehaviour", &AEnemyBehaviour::ms_oClass, ACalamitousBehaviour::CreateTObject, ACalamitousBehaviour::CreateTObjectInPlace,
                       ACalamitousBehaviour::InitialiseClass, ACalamitousBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(ACalamitousBehaviour), 16);
