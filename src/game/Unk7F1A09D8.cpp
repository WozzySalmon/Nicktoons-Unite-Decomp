// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorPatrick: the TClass object, GetClass, the functions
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

class AActorPatrick : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorPatrick();

    AActorPatrick() __asm__("fn_7F1A0A70");

    TUINT8 m_aUnk[0x4b4];
};

TClass *AActorPatrick::GetClass() const { return &ms_oClass; }
TObject *AActorPatrick::CreateTObject() { return new AActorPatrick(); }
TObject *AActorPatrick::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorPatrick(); }
void AActorPatrick::InitialiseClass() {}
void AActorPatrick::DeinitialiseClass() {}
TClass AActorPatrick::ms_oClass("AActorPatrick", &AActorTokenMiniGame::ms_oClass, AActorPatrick::CreateTObject, AActorPatrick::CreateTObjectInPlace,
                       AActorPatrick::InitialiseClass, AActorPatrick::DeinitialiseClass, 0x10000,
                       sizeof(AActorPatrick), 16);
