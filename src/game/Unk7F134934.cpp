// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropPrismMain: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropStatic {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropPrismMain : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropPrismMain();

    APropPrismMain() __asm__("fn_7F1349CC");

    TUINT8 m_aUnk[0x134];
};

TClass *APropPrismMain::GetClass() const { return &ms_oClass; }
TObject *APropPrismMain::CreateTObject() { return new APropPrismMain(); }
TObject *APropPrismMain::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropPrismMain(); }
void APropPrismMain::InitialiseClass() {}
void APropPrismMain::DeinitialiseClass() {}
TClass APropPrismMain::ms_oClass("APropPrismMain", &AWorldPropStatic::ms_oClass, APropPrismMain::CreateTObject, APropPrismMain::CreateTObjectInPlace,
                       APropPrismMain::InitialiseClass, APropPrismMain::DeinitialiseClass, 0x10000,
                       sizeof(APropPrismMain), 16);
