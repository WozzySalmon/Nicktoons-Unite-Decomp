// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFrontEndSplashState: the TClass object, GetClass, the functions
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

class AFrontEndSplashState {
    TDECLARE_CLASS();

public:
    AFrontEndSplashState() __asm__("fn_7F00880C");

    TUINT8 m_aUnk[0x148];
};

TClass *AFrontEndSplashState::GetClass() const { return &ms_oClass; }
TObject *AFrontEndSplashState::CreateTObject() { return (TObject *)new AFrontEndSplashState(); }
TObject *AFrontEndSplashState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFrontEndSplashState(); }
void AFrontEndSplashState::InitialiseClass() {}
void AFrontEndSplashState::DeinitialiseClass() {}
TClass AFrontEndSplashState::ms_oClass("AFrontEndSplashState", &AFrontEndState::ms_oClass, AFrontEndSplashState::CreateTObject, AFrontEndSplashState::CreateTObjectInPlace,
                       AFrontEndSplashState::InitialiseClass, AFrontEndSplashState::DeinitialiseClass, 0x10000,
                       sizeof(AFrontEndSplashState), 4);
