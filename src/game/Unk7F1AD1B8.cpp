// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAINetworkCreationState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGameState {
public:
    static TClass ms_oClass;
};

class AAINetworkCreationState {
    TDECLARE_CLASS();

public:
    AAINetworkCreationState() __asm__("fn_7F1B17D8");

    TUINT8 m_aUnk[0x10c];
};

TClass *AAINetworkCreationState::GetClass() const { return &ms_oClass; }
TObject *AAINetworkCreationState::CreateTObject() { return (TObject *)new AAINetworkCreationState(); }
TObject *AAINetworkCreationState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAINetworkCreationState(); }
void AAINetworkCreationState::InitialiseClass() {}
void AAINetworkCreationState::DeinitialiseClass() {}
TClass AAINetworkCreationState::ms_oClass("AAINetworkCreationState", &AGameState::ms_oClass, AAINetworkCreationState::CreateTObject, AAINetworkCreationState::CreateTObjectInPlace,
                       AAINetworkCreationState::InitialiseClass, AAINetworkCreationState::DeinitialiseClass, 0x10000,
                       sizeof(AAINetworkCreationState), 16);
