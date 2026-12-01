// Unit 0x7F1ADB7C-0x7F1B4744: the AI network code and AAINetworkCreationState.
// Only the class registration is written (from the class stub); the class
// layout is a placeholder of the right size, and the rest of the unit is
// still the original's code.
#include <new>
#include "game/AGameState.h"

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
