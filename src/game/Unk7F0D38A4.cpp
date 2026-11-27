// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJellyFish: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropPlatform {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AJellyFish : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AJellyFish();

    AJellyFish() __asm__("fn_7F0D393C");

    TUINT8 m_aUnk[0x264];
};

TClass *AJellyFish::GetClass() const { return &ms_oClass; }
TObject *AJellyFish::CreateTObject() { return new AJellyFish(); }
TObject *AJellyFish::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFish(); }
void AJellyFish::InitialiseClass() {}
void AJellyFish::DeinitialiseClass() {}
TClass AJellyFish::ms_oClass("AJellyFish", &APropPlatform::ms_oClass, AJellyFish::CreateTObject, AJellyFish::CreateTObjectInPlace,
                       AJellyFish::InitialiseClass, AJellyFish::DeinitialiseClass, 0x10000,
                       sizeof(AJellyFish), 16);
