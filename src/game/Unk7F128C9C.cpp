// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCrockerValve: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntityAnimated {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropCrockerValve : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropCrockerValve();

    APropCrockerValve() __asm__("fn_7F128D34");

    TUINT8 m_aUnk[0x174];
};

TClass *APropCrockerValve::GetClass() const { return &ms_oClass; }
TObject *APropCrockerValve::CreateTObject() { return new APropCrockerValve(); }
TObject *APropCrockerValve::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropCrockerValve(); }
void APropCrockerValve::InitialiseClass() {}
void APropCrockerValve::DeinitialiseClass() {}
TClass APropCrockerValve::ms_oClass("APropCrockerValve", &ANTWorldEntityAnimated::ms_oClass, APropCrockerValve::CreateTObject, APropCrockerValve::CreateTObjectInPlace,
                       APropCrockerValve::InitialiseClass, APropCrockerValve::DeinitialiseClass, 0x10000,
                       sizeof(APropCrockerValve), 16);
