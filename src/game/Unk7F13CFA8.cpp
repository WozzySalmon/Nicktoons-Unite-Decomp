// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWorldPropAnimated: the TClass object, GetClass, the functions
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

class AWorldPropAnimated : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AWorldPropAnimated();

    AWorldPropAnimated() __asm__("fn_7F13D040");

    TUINT8 m_aUnk[0x154];
};

TClass *AWorldPropAnimated::GetClass() const { return &ms_oClass; }
TObject *AWorldPropAnimated::CreateTObject() { return new AWorldPropAnimated(); }
TObject *AWorldPropAnimated::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWorldPropAnimated(); }
void AWorldPropAnimated::InitialiseClass() {}
void AWorldPropAnimated::DeinitialiseClass() {}
TClass AWorldPropAnimated::ms_oClass("AWorldPropAnimated", &ANTWorldEntityAnimated::ms_oClass, AWorldPropAnimated::CreateTObject, AWorldPropAnimated::CreateTObjectInPlace,
                       AWorldPropAnimated::InitialiseClass, AWorldPropAnimated::DeinitialiseClass, 0x10000,
                       sizeof(AWorldPropAnimated), 16);
