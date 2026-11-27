// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADoomsdayTrooper: the TClass object, GetClass, the functions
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

class ADoomsdayTrooper : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ADoomsdayTrooper();

    ADoomsdayTrooper(TINT a_iUnk = 0) __asm__("fn_7F0CE008");

    TUINT8 m_aUnk[0x5e4];
};

TClass *ADoomsdayTrooper::GetClass() const { return &ms_oClass; }
TObject *ADoomsdayTrooper::CreateTObject() { return new ADoomsdayTrooper(); }
TObject *ADoomsdayTrooper::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADoomsdayTrooper(); }
void ADoomsdayTrooper::InitialiseClass() {}
void ADoomsdayTrooper::DeinitialiseClass() {}
TClass ADoomsdayTrooper::ms_oClass("ADoomsdayTrooper", &AEnemy::ms_oClass, ADoomsdayTrooper::CreateTObject, ADoomsdayTrooper::CreateTObjectInPlace,
                       ADoomsdayTrooper::InitialiseClass, ADoomsdayTrooper::DeinitialiseClass, 0x10000,
                       sizeof(ADoomsdayTrooper), 16);
