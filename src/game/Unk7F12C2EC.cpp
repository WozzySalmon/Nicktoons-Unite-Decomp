// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropGeneratorMain: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropAnimated {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropGeneratorMain : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropGeneratorMain();

    APropGeneratorMain() __asm__("fn_7F12C384");

    TUINT8 m_aUnk[0x244];
};

TClass *APropGeneratorMain::GetClass() const { return &ms_oClass; }
TObject *APropGeneratorMain::CreateTObject() { return new APropGeneratorMain(); }
TObject *APropGeneratorMain::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropGeneratorMain(); }
void APropGeneratorMain::InitialiseClass() {}
void APropGeneratorMain::DeinitialiseClass() {}
TClass APropGeneratorMain::ms_oClass("APropGeneratorMain", &AWorldPropAnimated::ms_oClass, APropGeneratorMain::CreateTObject, APropGeneratorMain::CreateTObjectInPlace,
                       APropGeneratorMain::InitialiseClass, APropGeneratorMain::DeinitialiseClass, 0x10000,
                       sizeof(APropGeneratorMain), 16);
