// Stub written by tools/gen_class_stubs.py: only the registration of
// class AZombieFemale2: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AZombieBase {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AZombieFemale2 : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AZombieFemale2();

    AZombieFemale2() __asm__("fn_7F1A7220");

    TUINT8 m_aUnk[0x324];
};

TClass *AZombieFemale2::GetClass() const { return &ms_oClass; }
TObject *AZombieFemale2::CreateTObject() { return new AZombieFemale2(); }
TObject *AZombieFemale2::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AZombieFemale2(); }
void AZombieFemale2::InitialiseClass() {}
void AZombieFemale2::DeinitialiseClass() {}
TClass AZombieFemale2::ms_oClass("AZombieFemale2", &AZombieBase::ms_oClass, AZombieFemale2::CreateTObject, AZombieFemale2::CreateTObjectInPlace,
                       AZombieFemale2::InitialiseClass, AZombieFemale2::DeinitialiseClass, 0x10000,
                       sizeof(AZombieFemale2), 16);
