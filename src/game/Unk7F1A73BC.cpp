// Stub written by tools/gen_class_stubs.py: only the registration of
// class AZombieMale: the TClass object, GetClass, the functions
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

class AZombieMale : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AZombieMale();

    AZombieMale() __asm__("fn_7F1A7454");

    TUINT8 m_aUnk[0x324];
};

TClass *AZombieMale::GetClass() const { return &ms_oClass; }
TObject *AZombieMale::CreateTObject() { return new AZombieMale(); }
TObject *AZombieMale::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AZombieMale(); }
void AZombieMale::InitialiseClass() {}
void AZombieMale::DeinitialiseClass() {}
TClass AZombieMale::ms_oClass("AZombieMale", &AZombieBase::ms_oClass, AZombieMale::CreateTObject, AZombieMale::CreateTObjectInPlace,
                       AZombieMale::InitialiseClass, AZombieMale::DeinitialiseClass, 0x10000,
                       sizeof(AZombieMale), 16);
