// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSprinkler: the TClass object, GetClass, the functions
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

class APropSprinkler : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSprinkler();

    APropSprinkler() __asm__("fn_7F137D38");

    TUINT8 m_aUnk[0x174];
};

TClass *APropSprinkler::GetClass() const { return &ms_oClass; }
TObject *APropSprinkler::CreateTObject() { return new APropSprinkler(); }
TObject *APropSprinkler::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSprinkler(); }
void APropSprinkler::InitialiseClass() {}
void APropSprinkler::DeinitialiseClass() {}
TClass APropSprinkler::ms_oClass("APropSprinkler", &AWorldPropAnimated::ms_oClass, APropSprinkler::CreateTObject, APropSprinkler::CreateTObjectInPlace,
                       APropSprinkler::InitialiseClass, APropSprinkler::DeinitialiseClass, 0x10000,
                       sizeof(APropSprinkler), 16);
