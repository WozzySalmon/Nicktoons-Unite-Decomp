// Stub written by tools/gen_class_stubs.py: only the registration of
// class APopper: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class APopper : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APopper();

    APopper() __asm__("fn_7F103290");

    TUINT8 m_aUnk[0x3f4];
};

TClass *APopper::GetClass() const { return &ms_oClass; }
TObject *APopper::CreateTObject() { return new APopper(); }
TObject *APopper::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APopper(); }
void APopper::InitialiseClass() {}
void APopper::DeinitialiseClass() {}
TClass APopper::ms_oClass("APopper", &AEnemy::ms_oClass, APopper::CreateTObject, APopper::CreateTObjectInPlace,
                       APopper::InitialiseClass, APopper::DeinitialiseClass, 0x10000,
                       sizeof(APopper), 16);
