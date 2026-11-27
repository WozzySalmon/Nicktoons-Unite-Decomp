// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACalamitous: the TClass object, GetClass, the functions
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

class ACalamitous : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ACalamitous();

    ACalamitous() __asm__("fn_7F113A60");

    TUINT8 m_aUnk[0x864];
};

TClass *ACalamitous::GetClass() const { return &ms_oClass; }
TObject *ACalamitous::CreateTObject() { return new ACalamitous(); }
TObject *ACalamitous::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACalamitous(); }
void ACalamitous::InitialiseClass() {}
void ACalamitous::DeinitialiseClass() {}
TClass ACalamitous::ms_oClass("ACalamitous", &AEnemyBoss::ms_oClass, ACalamitous::CreateTObject, ACalamitous::CreateTObjectInPlace,
                       ACalamitous::InitialiseClass, ACalamitous::DeinitialiseClass, 0x10000,
                       sizeof(ACalamitous), 16);
