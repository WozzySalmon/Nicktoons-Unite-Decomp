// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorSam: the TClass object, GetClass, the functions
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

class AActorSam : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorSam();

    AActorSam() __asm__("fn_7F1A0EC8");

    TUINT8 m_aUnk[0x4a4];
};

TClass *AActorSam::GetClass() const { return &ms_oClass; }
TObject *AActorSam::CreateTObject() { return new AActorSam(); }
TObject *AActorSam::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorSam(); }
void AActorSam::InitialiseClass() {}
void AActorSam::DeinitialiseClass() {}
TClass AActorSam::ms_oClass("AActorSam", &AActorTokenMiniGame::ms_oClass, AActorSam::CreateTObject, AActorSam::CreateTObjectInPlace,
                       AActorSam::InitialiseClass, AActorSam::DeinitialiseClass, 0x10000,
                       sizeof(AActorSam), 16);
