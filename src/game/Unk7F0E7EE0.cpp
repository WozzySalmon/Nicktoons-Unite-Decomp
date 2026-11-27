// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJellyFishHarvesterBottom: the TClass object, GetClass, the functions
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

class AJellyFishHarvesterBottom : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AJellyFishHarvesterBottom();

    AJellyFishHarvesterBottom() __asm__("fn_7F0E7F78");

    TUINT8 m_aUnk[0x144];
};

TClass *AJellyFishHarvesterBottom::GetClass() const { return &ms_oClass; }
TObject *AJellyFishHarvesterBottom::CreateTObject() { return new AJellyFishHarvesterBottom(); }
TObject *AJellyFishHarvesterBottom::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishHarvesterBottom(); }
void AJellyFishHarvesterBottom::InitialiseClass() {}
void AJellyFishHarvesterBottom::DeinitialiseClass() {}
TClass AJellyFishHarvesterBottom::ms_oClass("AJellyFishHarvesterBottom", &ANTWorldEntityAnimated::ms_oClass, AJellyFishHarvesterBottom::CreateTObject, AJellyFishHarvesterBottom::CreateTObjectInPlace,
                       AJellyFishHarvesterBottom::InitialiseClass, AJellyFishHarvesterBottom::DeinitialiseClass, 0x10000,
                       sizeof(AJellyFishHarvesterBottom), 16);
