// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADeathZone: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class ADeathZone : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ADeathZone();

    ADeathZone() __asm__("fn_7F15E694");

    TUINT8 m_aUnk[0x1b4];
};

TClass *ADeathZone::GetClass() const { return &ms_oClass; }
TObject *ADeathZone::CreateTObject() { return new ADeathZone(); }
TObject *ADeathZone::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADeathZone(); }
void ADeathZone::InitialiseClass() {}
void ADeathZone::DeinitialiseClass() {}
TClass ADeathZone::ms_oClass("ADeathZone", &ANTWorldEntity::ms_oClass, ADeathZone::CreateTObject, ADeathZone::CreateTObjectInPlace,
                       ADeathZone::InitialiseClass, ADeathZone::DeinitialiseClass, 0x10000,
                       sizeof(ADeathZone), 16);
