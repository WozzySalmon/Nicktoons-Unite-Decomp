// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFrontEndMainMenuState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AFrontEndState {
public:
    static TClass ms_oClass;
};

class AFrontEndMainMenuState {
    TDECLARE_CLASS();

public:
    AFrontEndMainMenuState(TINT a_iUnk = 0) __asm__("fn_7F006CDC");

    TUINT8 m_aUnk[0x74];
};

TClass *AFrontEndMainMenuState::GetClass() const { return &ms_oClass; }
TObject *AFrontEndMainMenuState::CreateTObject() { return (TObject *)new AFrontEndMainMenuState(); }
TObject *AFrontEndMainMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFrontEndMainMenuState(); }
void AFrontEndMainMenuState::InitialiseClass() {}
void AFrontEndMainMenuState::DeinitialiseClass() {}
TClass AFrontEndMainMenuState::ms_oClass("AFrontEndMainMenuState", &AFrontEndState::ms_oClass, AFrontEndMainMenuState::CreateTObject, AFrontEndMainMenuState::CreateTObjectInPlace,
                       AFrontEndMainMenuState::InitialiseClass, AFrontEndMainMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AFrontEndMainMenuState), 4);
