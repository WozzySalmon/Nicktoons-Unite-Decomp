// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFleabotBoss: the TClass object, GetClass, the functions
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

class AFleabotBoss : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AFleabotBoss();

    AFleabotBoss() __asm__("fn_7F0FECB8");

    TUINT8 m_aUnk[0x584];
};

TClass *AFleabotBoss::GetClass() const { return &ms_oClass; }
TObject *AFleabotBoss::CreateTObject() { return new AFleabotBoss(); }
TObject *AFleabotBoss::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFleabotBoss(); }
void AFleabotBoss::InitialiseClass() {}
void AFleabotBoss::DeinitialiseClass() {}
TClass AFleabotBoss::ms_oClass("AFleabotBoss", &AEnemyBoss::ms_oClass, AFleabotBoss::CreateTObject, AFleabotBoss::CreateTObjectInPlace,
                       AFleabotBoss::InitialiseClass, AFleabotBoss::DeinitialiseClass, 0x10000,
                       sizeof(AFleabotBoss), 16);
