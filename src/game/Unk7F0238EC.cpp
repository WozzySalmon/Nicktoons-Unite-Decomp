// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANamedAnimationSet: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

// A base class with 0x4 bytes of data before TObject.
class TStubBase4 {
    TUINT8 m_aUnk[0x4];
};

class ANamedAnimationSet : public TStubBase4, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ANamedAnimationSet();

    ANamedAnimationSet() __asm__("fn_7F023984");

    TUINT8 m_aUnk[0x20];
};

TClass *ANamedAnimationSet::GetClass() const { return &ms_oClass; }
TObject *ANamedAnimationSet::CreateTObject() { return new ANamedAnimationSet(); }
TObject *ANamedAnimationSet::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ANamedAnimationSet(); }
void ANamedAnimationSet::InitialiseClass() {}
void ANamedAnimationSet::DeinitialiseClass() {}
TClass ANamedAnimationSet::ms_oClass("ANamedAnimationSet", &TObject::ms_oClass, ANamedAnimationSet::CreateTObject, ANamedAnimationSet::CreateTObjectInPlace,
                       ANamedAnimationSet::InitialiseClass, ANamedAnimationSet::DeinitialiseClass, 0x10000,
                       sizeof(ANamedAnimationSet), 4);
