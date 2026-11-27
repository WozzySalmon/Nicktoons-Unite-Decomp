// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSnapTo: the TClass object, GetClass, the functions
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

class APropSnapTo : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSnapTo();

    APropSnapTo() __asm__("fn_7F137638");

    TUINT8 m_aUnk[0xc4];
};

TClass *APropSnapTo::GetClass() const { return &ms_oClass; }
TObject *APropSnapTo::CreateTObject() { return new APropSnapTo(); }
TObject *APropSnapTo::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSnapTo(); }
void APropSnapTo::InitialiseClass() {}
void APropSnapTo::DeinitialiseClass() {}
TClass APropSnapTo::ms_oClass("APropSnapTo", &ANTWorldEntity::ms_oClass, APropSnapTo::CreateTObject, APropSnapTo::CreateTObjectInPlace,
                       APropSnapTo::InitialiseClass, APropSnapTo::DeinitialiseClass, 0x10000,
                       sizeof(APropSnapTo), 16);
