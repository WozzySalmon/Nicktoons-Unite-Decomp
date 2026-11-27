// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileDoodleBob: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

// A base class with 0x8 bytes of data before TObject.
class TStubBase8 {
    TUINT8 m_aUnk[0x8];
};

class AProjectileDoodleBob : public TStubBase8, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileDoodleBob();

    AProjectileDoodleBob() __asm__("fn_7F17BAC0");

    TUINT8 m_aUnk[0xb4];
};

TClass *AProjectileDoodleBob::GetClass() const { return &ms_oClass; }
TObject *AProjectileDoodleBob::CreateTObject() { return new AProjectileDoodleBob(); }
TObject *AProjectileDoodleBob::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AProjectileDoodleBob(); }
void AProjectileDoodleBob::InitialiseClass() {}
void AProjectileDoodleBob::DeinitialiseClass() {}
TClass AProjectileDoodleBob::ms_oClass("AProjectileDoodleBob", &TObject::ms_oClass, AProjectileDoodleBob::CreateTObject, AProjectileDoodleBob::CreateTObjectInPlace,
                       AProjectileDoodleBob::InitialiseClass, AProjectileDoodleBob::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileDoodleBob), 16);
