// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorWanda: the TClass object, GetClass, the functions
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

class AActorWanda : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorWanda();

    AActorWanda() __asm__("fn_7F1A25F4");

    TUINT8 m_aUnk[0x4a4];
};

TClass *AActorWanda::GetClass() const { return &ms_oClass; }
TObject *AActorWanda::CreateTObject() { return new AActorWanda(); }
TObject *AActorWanda::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorWanda(); }
void AActorWanda::InitialiseClass() {}
void AActorWanda::DeinitialiseClass() {}
TClass AActorWanda::ms_oClass("AActorWanda", &AActorTokenMiniGame::ms_oClass, AActorWanda::CreateTObject, AActorWanda::CreateTObjectInPlace,
                       AActorWanda::InitialiseClass, AActorWanda::DeinitialiseClass, 0x10000,
                       sizeof(AActorWanda), 16);
