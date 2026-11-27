// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorTucker: the TClass object, GetClass, the functions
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

class AActorTucker : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorTucker();

    AActorTucker() __asm__("fn_7F1A2384");

    TUINT8 m_aUnk[0x4a4];
};

TClass *AActorTucker::GetClass() const { return &ms_oClass; }
TObject *AActorTucker::CreateTObject() { return new AActorTucker(); }
TObject *AActorTucker::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorTucker(); }
void AActorTucker::InitialiseClass() {}
void AActorTucker::DeinitialiseClass() {}
TClass AActorTucker::ms_oClass("AActorTucker", &AActorTokenMiniGame::ms_oClass, AActorTucker::CreateTObject, AActorTucker::CreateTObjectInPlace,
                       AActorTucker::InitialiseClass, AActorTucker::DeinitialiseClass, 0x10000,
                       sizeof(AActorTucker), 16);
