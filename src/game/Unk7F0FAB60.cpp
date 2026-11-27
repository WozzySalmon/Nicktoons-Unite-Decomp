// Stub written by tools/gen_class_stubs.py: only the registration of
// class AMiniFleabot: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class AMiniFleabot : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AMiniFleabot();

    AMiniFleabot() __asm__("fn_7F0FABF8");

    TUINT8 m_aUnk[0x4e4];
};

TClass *AMiniFleabot::GetClass() const { return &ms_oClass; }
TObject *AMiniFleabot::CreateTObject() { return new AMiniFleabot(); }
TObject *AMiniFleabot::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AMiniFleabot(); }
void AMiniFleabot::InitialiseClass() {}
void AMiniFleabot::DeinitialiseClass() {}
TClass AMiniFleabot::ms_oClass("AMiniFleabot", &AEnemy::ms_oClass, AMiniFleabot::CreateTObject, AMiniFleabot::CreateTObjectInPlace,
                       AMiniFleabot::InitialiseClass, AMiniFleabot::DeinitialiseClass, 0x10000,
                       sizeof(AMiniFleabot), 16);
