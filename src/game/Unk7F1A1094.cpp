// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorSandy: the TClass object, GetClass, the functions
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

class AActorSandy : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorSandy();

    AActorSandy() __asm__("fn_7F1A112C");

    TUINT8 m_aUnk[0x4a4];
};

TClass *AActorSandy::GetClass() const { return &ms_oClass; }
TObject *AActorSandy::CreateTObject() { return new AActorSandy(); }
TObject *AActorSandy::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorSandy(); }
void AActorSandy::InitialiseClass() {}
void AActorSandy::DeinitialiseClass() {}
TClass AActorSandy::ms_oClass("AActorSandy", &AActorTokenMiniGame::ms_oClass, AActorSandy::CreateTObject, AActorSandy::CreateTObjectInPlace,
                       AActorSandy::InitialiseClass, AActorSandy::DeinitialiseClass, 0x10000,
                       sizeof(AActorSandy), 16);
