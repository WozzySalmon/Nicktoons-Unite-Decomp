// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFlyingDutchman: the TClass object, GetClass, the functions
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

class AFlyingDutchman : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AFlyingDutchman();

    AFlyingDutchman() __asm__("fn_7F1A3DB8");

    TUINT8 m_aUnk[0x4b4];
};

TClass *AFlyingDutchman::GetClass() const { return &ms_oClass; }
TObject *AFlyingDutchman::CreateTObject() { return new AFlyingDutchman(); }
TObject *AFlyingDutchman::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFlyingDutchman(); }
void AFlyingDutchman::InitialiseClass() {}
void AFlyingDutchman::DeinitialiseClass() {}
TClass AFlyingDutchman::ms_oClass("AFlyingDutchman", &AActorTokenMiniGame::ms_oClass, AFlyingDutchman::CreateTObject, AFlyingDutchman::CreateTObjectInPlace,
                       AFlyingDutchman::InitialiseClass, AFlyingDutchman::DeinitialiseClass, 0x10000,
                       sizeof(AFlyingDutchman), 16);
