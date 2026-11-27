// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAISteer: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTEntityComponent {
public:
    static TClass ms_oClass;
};

class AAISteer {
    TDECLARE_CLASS();

public:
    AAISteer() __asm__("fn_7F1B5D18");

    TUINT8 m_aUnk[0xdc];
};

TClass *AAISteer::GetClass() const { return &ms_oClass; }
TObject *AAISteer::CreateTObject() { return (TObject *)new AAISteer(); }
TObject *AAISteer::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAISteer(); }
void AAISteer::InitialiseClass() {}
void AAISteer::DeinitialiseClass() {}
TClass AAISteer::ms_oClass("AAISteer", &ANTEntityComponent::ms_oClass, AAISteer::CreateTObject, AAISteer::CreateTObjectInPlace,
                       AAISteer::InitialiseClass, AAISteer::DeinitialiseClass, 0x10000,
                       sizeof(AAISteer), 16);
