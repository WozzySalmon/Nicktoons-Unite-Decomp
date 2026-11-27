// Stub written by tools/gen_class_stubs.py: only the registration of
// class AHardDeathZone: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ADeathZone {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AHardDeathZone : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AHardDeathZone();

    AHardDeathZone() __asm__("fn_7F15FBF4");

    TUINT8 m_aUnk[0x1c4];
};

TClass *AHardDeathZone::GetClass() const { return &ms_oClass; }
TObject *AHardDeathZone::CreateTObject() { return new AHardDeathZone(); }
TObject *AHardDeathZone::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AHardDeathZone(); }
void AHardDeathZone::InitialiseClass() {}
void AHardDeathZone::DeinitialiseClass() {}
TClass AHardDeathZone::ms_oClass("AHardDeathZone", &ADeathZone::ms_oClass, AHardDeathZone::CreateTObject, AHardDeathZone::CreateTObjectInPlace,
                       AHardDeathZone::InitialiseClass, AHardDeathZone::DeinitialiseClass, 0x10000,
                       sizeof(AHardDeathZone), 16);
