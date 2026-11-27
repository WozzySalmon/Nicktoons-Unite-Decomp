// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADoomsdayTrooperUW: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ADoomsdayTrooper {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class ADoomsdayTrooperUW : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ADoomsdayTrooperUW();

    ADoomsdayTrooperUW() __asm__("fn_7F0D320C");

    TUINT8 m_aUnk[0x5e4];
};

TClass *ADoomsdayTrooperUW::GetClass() const { return &ms_oClass; }
TObject *ADoomsdayTrooperUW::CreateTObject() { return new ADoomsdayTrooperUW(); }
TObject *ADoomsdayTrooperUW::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADoomsdayTrooperUW(); }
void ADoomsdayTrooperUW::InitialiseClass() {}
void ADoomsdayTrooperUW::DeinitialiseClass() {}
TClass ADoomsdayTrooperUW::ms_oClass("ADoomsdayTrooperUW", &ADoomsdayTrooper::ms_oClass, ADoomsdayTrooperUW::CreateTObject, ADoomsdayTrooperUW::CreateTObjectInPlace,
                       ADoomsdayTrooperUW::InitialiseClass, ADoomsdayTrooperUW::DeinitialiseClass, 0x10000,
                       sizeof(ADoomsdayTrooperUW), 16);
