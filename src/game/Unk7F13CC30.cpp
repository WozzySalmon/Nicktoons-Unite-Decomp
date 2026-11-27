// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATimer: the TClass object, GetClass, the functions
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

class ATimer : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ATimer();

    ATimer() __asm__("fn_7F13CCC8");

    TUINT8 m_aUnk[0xd4];
};

TClass *ATimer::GetClass() const { return &ms_oClass; }
TObject *ATimer::CreateTObject() { return new ATimer(); }
TObject *ATimer::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ATimer(); }
void ATimer::InitialiseClass() {}
void ATimer::DeinitialiseClass() {}
TClass ATimer::ms_oClass("ATimer", &ANTWorldEntity::ms_oClass, ATimer::CreateTObject, ATimer::CreateTObjectInPlace,
                       ATimer::InitialiseClass, ATimer::DeinitialiseClass, 0x10000,
                       sizeof(ATimer), 16);
