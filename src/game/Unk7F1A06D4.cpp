// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorJorgen: the TClass object, GetClass, the functions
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

class AActorJorgen : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActorJorgen();

    AActorJorgen() __asm__("fn_7F1A076C");

    TUINT8 m_aUnk[0x4a4];
};

TClass *AActorJorgen::GetClass() const { return &ms_oClass; }
TObject *AActorJorgen::CreateTObject() { return new AActorJorgen(); }
TObject *AActorJorgen::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActorJorgen(); }
void AActorJorgen::InitialiseClass() {}
void AActorJorgen::DeinitialiseClass() {}
TClass AActorJorgen::ms_oClass("AActorJorgen", &AActorTokenMiniGame::ms_oClass, AActorJorgen::CreateTObject, AActorJorgen::CreateTObjectInPlace,
                       AActorJorgen::InitialiseClass, AActorJorgen::DeinitialiseClass, 0x10000,
                       sizeof(AActorJorgen), 16);
