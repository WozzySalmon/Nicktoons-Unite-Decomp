// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGameState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGameState {
    TDECLARE_CLASS();

public:
    AGameState() __asm__("fn_7F0101D4");

    TUINT8 m_aUnk[0x54];
};

TClass *AGameState::GetClass() const { return &ms_oClass; }
TObject *AGameState::CreateTObject() { return (TObject *)new AGameState(); }
TObject *AGameState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGameState(); }
void AGameState::InitialiseClass() {}
void AGameState::DeinitialiseClass() {}
TClass AGameState::ms_oClass("AGameState", &TObject::ms_oClass, AGameState::CreateTObject, AGameState::CreateTObjectInPlace,
                       AGameState::InitialiseClass, AGameState::DeinitialiseClass, 0x10000,
                       sizeof(AGameState), 4);
