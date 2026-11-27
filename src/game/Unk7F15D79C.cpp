// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABarrier: the TClass object, GetClass, the functions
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

class ABarrier : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ABarrier();

    ABarrier() __asm__("fn_7F15D834");

    TUINT8 m_aUnk[0xb4];
};

TClass *ABarrier::GetClass() const { return &ms_oClass; }
TObject *ABarrier::CreateTObject() { return new ABarrier(); }
TObject *ABarrier::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ABarrier(); }
void ABarrier::InitialiseClass() {}
void ABarrier::DeinitialiseClass() {}
TClass ABarrier::ms_oClass("ABarrier", &ANTWorldEntity::ms_oClass, ABarrier::CreateTObject, ABarrier::CreateTObjectInPlace,
                       ABarrier::InitialiseClass, ABarrier::DeinitialiseClass, 0x10000,
                       sizeof(ABarrier), 16);
