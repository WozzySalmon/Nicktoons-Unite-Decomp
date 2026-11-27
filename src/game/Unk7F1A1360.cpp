// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorTokenMiniGame: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropAnimated {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AActorTokenMiniGame : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorTokenMiniGame();

    AActorTokenMiniGame() __asm__("fn_7F1A13F8");

    TUINT8 m_aUnk[0x4a4];
};

TClass *AActorTokenMiniGame::GetClass() const { return &ms_oClass; }
TObject *AActorTokenMiniGame::CreateTObject() { return new AActorTokenMiniGame(); }
TObject *AActorTokenMiniGame::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorTokenMiniGame(); }
void AActorTokenMiniGame::InitialiseClass() {}
void AActorTokenMiniGame::DeinitialiseClass() {}
TClass AActorTokenMiniGame::ms_oClass("AActorTokenMiniGame", &AWorldPropAnimated::ms_oClass, AActorTokenMiniGame::CreateTObject, AActorTokenMiniGame::CreateTObjectInPlace,
                       AActorTokenMiniGame::InitialiseClass, AActorTokenMiniGame::DeinitialiseClass, 0x10000,
                       sizeof(AActorTokenMiniGame), 16);
