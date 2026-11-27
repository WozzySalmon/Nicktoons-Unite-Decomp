// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAIMoveProbe: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANavigatingComponent {
public:
    static TClass ms_oClass;
};

class AAIMoveProbe {
    TDECLARE_CLASS();

public:
    AAIMoveProbe() __asm__("fn_7F1BA460");

    TUINT8 m_aUnk[0x4c];
};

TClass *AAIMoveProbe::GetClass() const { return &ms_oClass; }
TObject *AAIMoveProbe::CreateTObject() { return (TObject *)new AAIMoveProbe(); }
TObject *AAIMoveProbe::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAIMoveProbe(); }
TClass AAIMoveProbe::ms_oClass("AAIMoveProbe", &ANavigatingComponent::ms_oClass, AAIMoveProbe::CreateTObject, AAIMoveProbe::CreateTObjectInPlace,
                       AAIMoveProbe::InitialiseClass, AAIMoveProbe::DeinitialiseClass, 0x10000,
                       sizeof(AAIMoveProbe), 16);
