// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACalamitousTurret: the TClass object, GetClass, the functions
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

class ACalamitousTurret : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ACalamitousTurret();

    ACalamitousTurret() __asm__("fn_7F11BEB4");

    TUINT8 m_aUnk[0x144];
};

TClass *ACalamitousTurret::GetClass() const { return &ms_oClass; }
TObject *ACalamitousTurret::CreateTObject() { return new ACalamitousTurret(); }
TObject *ACalamitousTurret::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACalamitousTurret(); }
void ACalamitousTurret::InitialiseClass() {}
void ACalamitousTurret::DeinitialiseClass() {}
TClass ACalamitousTurret::ms_oClass("ACalamitousTurret", &ANTWorldEntityAnimated::ms_oClass, ACalamitousTurret::CreateTObject, ACalamitousTurret::CreateTObjectInPlace,
                       ACalamitousTurret::InitialiseClass, ACalamitousTurret::DeinitialiseClass, 0x10000,
                       sizeof(ACalamitousTurret), 16);
