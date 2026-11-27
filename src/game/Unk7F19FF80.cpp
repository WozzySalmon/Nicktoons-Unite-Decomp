// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorGoddard: the TClass object, GetClass, the functions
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

class AActorGoddard : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorGoddard();

    AActorGoddard() __asm__("fn_7F1A0018");

    TUINT8 m_aUnk[0x4a4];
};

TClass *AActorGoddard::GetClass() const { return &ms_oClass; }
TObject *AActorGoddard::CreateTObject() { return new AActorGoddard(); }
TObject *AActorGoddard::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorGoddard(); }
void AActorGoddard::InitialiseClass() {}
void AActorGoddard::DeinitialiseClass() {}
TClass AActorGoddard::ms_oClass("AActorGoddard", &AActorTokenMiniGame::ms_oClass, AActorGoddard::CreateTObject, AActorGoddard::CreateTObjectInPlace,
                       AActorGoddard::InitialiseClass, AActorGoddard::DeinitialiseClass, 0x10000,
                       sizeof(AActorGoddard), 16);
