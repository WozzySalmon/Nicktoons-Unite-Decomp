// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACrocker: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemyBoss {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class ACrocker : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ACrocker();

    ACrocker() __asm__("fn_7F10AFA0");

    TUINT8 m_aUnk[0x664];
};

TClass *ACrocker::GetClass() const { return &ms_oClass; }
TObject *ACrocker::CreateTObject() { return new ACrocker(); }
TObject *ACrocker::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrocker(); }
void ACrocker::InitialiseClass() {}
void ACrocker::DeinitialiseClass() {}
TClass ACrocker::ms_oClass("ACrocker", &AEnemyBoss::ms_oClass, ACrocker::CreateTObject, ACrocker::CreateTObjectInPlace,
                       ACrocker::InitialiseClass, ACrocker::DeinitialiseClass, 0x10000,
                       sizeof(ACrocker), 16);
