// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADoomsdayTrooperShielded: the TClass object, GetClass, the functions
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

class ADoomsdayTrooperShielded : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ADoomsdayTrooperShielded();

    ADoomsdayTrooperShielded(TINT a_iUnk = 0) __asm__("fn_7F0D3458");

    TUINT8 m_aUnk[0x5e4];
};

TClass *ADoomsdayTrooperShielded::GetClass() const { return &ms_oClass; }
TObject *ADoomsdayTrooperShielded::CreateTObject() { return new ADoomsdayTrooperShielded(); }
TObject *ADoomsdayTrooperShielded::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADoomsdayTrooperShielded(); }
void ADoomsdayTrooperShielded::InitialiseClass() {}
void ADoomsdayTrooperShielded::DeinitialiseClass() {}
TClass ADoomsdayTrooperShielded::ms_oClass("ADoomsdayTrooperShielded", &ADoomsdayTrooper::ms_oClass, ADoomsdayTrooperShielded::CreateTObject, ADoomsdayTrooperShielded::CreateTObjectInPlace,
                       ADoomsdayTrooperShielded::InitialiseClass, ADoomsdayTrooperShielded::DeinitialiseClass, 0x10000,
                       sizeof(ADoomsdayTrooperShielded), 16);
