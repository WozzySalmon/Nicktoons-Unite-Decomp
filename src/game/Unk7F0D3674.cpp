// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADoomsdayTrooperShieldedUW: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ADoomsdayTrooperShielded {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class ADoomsdayTrooperShieldedUW : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ADoomsdayTrooperShieldedUW();

    ADoomsdayTrooperShieldedUW() __asm__("fn_7F0D370C");

    TUINT8 m_aUnk[0x5e4];
};

TClass *ADoomsdayTrooperShieldedUW::GetClass() const { return &ms_oClass; }
TObject *ADoomsdayTrooperShieldedUW::CreateTObject() { return new ADoomsdayTrooperShieldedUW(); }
TObject *ADoomsdayTrooperShieldedUW::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADoomsdayTrooperShieldedUW(); }
void ADoomsdayTrooperShieldedUW::InitialiseClass() {}
void ADoomsdayTrooperShieldedUW::DeinitialiseClass() {}
TClass ADoomsdayTrooperShieldedUW::ms_oClass("ADoomsdayTrooperShieldedUW", &ADoomsdayTrooperShielded::ms_oClass, ADoomsdayTrooperShieldedUW::CreateTObject, ADoomsdayTrooperShieldedUW::CreateTObjectInPlace,
                       ADoomsdayTrooperShieldedUW::InitialiseClass, ADoomsdayTrooperShieldedUW::DeinitialiseClass, 0x10000,
                       sizeof(ADoomsdayTrooperShieldedUW), 16);
