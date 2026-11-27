// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABoxGhost: the TClass object, GetClass, the functions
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

class ABoxGhost : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ABoxGhost();

    ABoxGhost() __asm__("fn_7F1A2AC8");

    TUINT8 m_aUnk[0x4b4];
};

TClass *ABoxGhost::GetClass() const { return &ms_oClass; }
TObject *ABoxGhost::CreateTObject() { return new ABoxGhost(); }
TObject *ABoxGhost::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ABoxGhost(); }
void ABoxGhost::InitialiseClass() {}
void ABoxGhost::DeinitialiseClass() {}
TClass ABoxGhost::ms_oClass("ABoxGhost", &AActorTokenMiniGame::ms_oClass, ABoxGhost::CreateTObject, ABoxGhost::CreateTObjectInPlace,
                       ABoxGhost::InitialiseClass, ABoxGhost::DeinitialiseClass, 0x10000,
                       sizeof(ABoxGhost), 16);
