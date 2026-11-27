// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADamageBarrier: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class ADamageBarrier : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ADamageBarrier();

    ADamageBarrier() __asm__("fn_7F15DCA8");

    TUINT8 m_aUnk[0xc4];
};

TClass *ADamageBarrier::GetClass() const { return &ms_oClass; }
TObject *ADamageBarrier::CreateTObject() { return new ADamageBarrier(); }
TObject *ADamageBarrier::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADamageBarrier(); }
void ADamageBarrier::InitialiseClass() {}
void ADamageBarrier::DeinitialiseClass() {}
TClass ADamageBarrier::ms_oClass("ADamageBarrier", &ANTWorldEntity::ms_oClass, ADamageBarrier::CreateTObject, ADamageBarrier::CreateTObjectInPlace,
                       ADamageBarrier::InitialiseClass, ADamageBarrier::DeinitialiseClass, 0x10000,
                       sizeof(ADamageBarrier), 16);
