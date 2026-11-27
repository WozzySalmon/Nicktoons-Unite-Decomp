// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorCosmo: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AActorTokenMiniGame {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AActorCosmo : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorCosmo();

    AActorCosmo() __asm__("fn_7F19E92C");

    TUINT8 m_aUnk[0x4a4];
};

TClass *AActorCosmo::GetClass() const { return &ms_oClass; }
TObject *AActorCosmo::CreateTObject() { return new AActorCosmo(); }
TObject *AActorCosmo::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorCosmo(); }
void AActorCosmo::InitialiseClass() {}
void AActorCosmo::DeinitialiseClass() {}
TClass AActorCosmo::ms_oClass("AActorCosmo", &AActorTokenMiniGame::ms_oClass, AActorCosmo::CreateTObject, AActorCosmo::CreateTObjectInPlace,
                       AActorCosmo::InitialiseClass, AActorCosmo::DeinitialiseClass, 0x10000,
                       sizeof(AActorCosmo), 16);
