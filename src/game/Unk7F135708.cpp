// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropShieldGenerator: the TClass object, GetClass, the functions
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

class APropShieldGenerator : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropShieldGenerator();

    APropShieldGenerator() __asm__("fn_7F1357A0");

    TUINT8 m_aUnk[0x1c4];
};

TClass *APropShieldGenerator::GetClass() const { return &ms_oClass; }
TObject *APropShieldGenerator::CreateTObject() { return new APropShieldGenerator(); }
TObject *APropShieldGenerator::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropShieldGenerator(); }
void APropShieldGenerator::InitialiseClass() {}
void APropShieldGenerator::DeinitialiseClass() {}
TClass APropShieldGenerator::ms_oClass("APropShieldGenerator", &AWorldPropAnimated::ms_oClass, APropShieldGenerator::CreateTObject, APropShieldGenerator::CreateTObjectInPlace,
                       APropShieldGenerator::InitialiseClass, APropShieldGenerator::DeinitialiseClass, 0x10000,
                       sizeof(APropShieldGenerator), 16);
