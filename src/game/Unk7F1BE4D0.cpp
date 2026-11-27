// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAIPathFinder: the TClass object, GetClass, the functions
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

class AAIPathFinder {
    TDECLARE_CLASS();

public:
    AAIPathFinder() __asm__("fn_7F1BE540");

    TUINT8 m_aUnk[0x9c];
};

TClass *AAIPathFinder::GetClass() const { return &ms_oClass; }
TObject *AAIPathFinder::CreateTObject() { return (TObject *)new AAIPathFinder(); }
TObject *AAIPathFinder::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAIPathFinder(); }
void AAIPathFinder::InitialiseClass() {}
void AAIPathFinder::DeinitialiseClass() {}
TClass AAIPathFinder::ms_oClass("AAIPathFinder", &ANavigatingComponent::ms_oClass, AAIPathFinder::CreateTObject, AAIPathFinder::CreateTObjectInPlace,
                       AAIPathFinder::InitialiseClass, AAIPathFinder::DeinitialiseClass, 0x10000,
                       sizeof(AAIPathFinder), 16);
