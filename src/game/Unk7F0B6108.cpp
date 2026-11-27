// Stub written by tools/gen_class_stubs.py: only the registration of
// class AActorComponent: the TClass object, GetClass, the functions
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

class AActorComponent {
    TDECLARE_CLASS();

public:
    AActorComponent() __asm__("fn_7F0B6178");

    TUINT8 m_aUnk[0x4c];
};

TClass *AActorComponent::GetClass() const { return &ms_oClass; }
TObject *AActorComponent::CreateTObject() { return (TObject *)new AActorComponent(); }
TObject *AActorComponent::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AActorComponent(); }
void AActorComponent::InitialiseClass() {}
void AActorComponent::DeinitialiseClass() {}
TClass AActorComponent::ms_oClass("AActorComponent", &ANTEntityComponent::ms_oClass, AActorComponent::CreateTObject, AActorComponent::CreateTObjectInPlace,
                       AActorComponent::InitialiseClass, AActorComponent::DeinitialiseClass, 0x10000,
                       sizeof(AActorComponent), 16);
