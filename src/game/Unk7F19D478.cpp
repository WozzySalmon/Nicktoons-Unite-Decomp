// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActor: the TClass object, GetClass, the functions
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

class AActor : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AActor();

    AActor() __asm__("fn_7F19D510");

    TUINT8 m_aUnk[0x154];
};

TClass *AActor::GetClass() const { return &ms_oClass; }
TObject *AActor::CreateTObject() { return new AActor(); }
TObject *AActor::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AActor(); }
void AActor::InitialiseClass() {}
void AActor::DeinitialiseClass() {}
TClass AActor::ms_oClass("AActor", &ANTWorldEntityAnimated::ms_oClass, AActor::CreateTObject, AActor::CreateTObjectInPlace,
                       AActor::InitialiseClass, AActor::DeinitialiseClass, 0x10000,
                       sizeof(AActor), 16);
