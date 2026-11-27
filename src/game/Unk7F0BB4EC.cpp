// Stub written by tools/gen_class_stubs.py: only the registration of
// class APlayerInputComponent: the TClass object, GetClass, the functions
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

class APlayerInputComponent {
    TDECLARE_CLASS();

public:
    APlayerInputComponent() __asm__("fn_7F0BB55C");

    TUINT8 m_aUnk[0x9c];
};

TClass *APlayerInputComponent::GetClass() const { return &ms_oClass; }
TObject *APlayerInputComponent::CreateTObject() { return (TObject *)new APlayerInputComponent(); }
TObject *APlayerInputComponent::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APlayerInputComponent(); }
void APlayerInputComponent::InitialiseClass() {}
void APlayerInputComponent::DeinitialiseClass() {}
TClass APlayerInputComponent::ms_oClass("APlayerInputComponent", &ANTEntityComponent::ms_oClass, APlayerInputComponent::CreateTObject, APlayerInputComponent::CreateTObjectInPlace,
                       APlayerInputComponent::InitialiseClass, APlayerInputComponent::DeinitialiseClass, 0x10000,
                       sizeof(APlayerInputComponent), 16);
