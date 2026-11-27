// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAnimationBreakpointSound: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AAnimationBreakpoint {
public:
    static TClass ms_oClass;
};

class AAnimationBreakpointSound {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointSound() __asm__("fn_7F026A14");

    TUINT8 m_aUnk[0x8];
};

TClass *AAnimationBreakpointSound::GetClass() const { return &ms_oClass; }
TObject *AAnimationBreakpointSound::CreateTObject() { return (TObject *)new AAnimationBreakpointSound(); }
TObject *AAnimationBreakpointSound::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAnimationBreakpointSound(); }
void AAnimationBreakpointSound::InitialiseClass() {}
void AAnimationBreakpointSound::DeinitialiseClass() {}
TClass AAnimationBreakpointSound::ms_oClass("AAnimationBreakpointSound", &AAnimationBreakpoint::ms_oClass, AAnimationBreakpointSound::CreateTObject, AAnimationBreakpointSound::CreateTObjectInPlace,
                       AAnimationBreakpointSound::InitialiseClass, AAnimationBreakpointSound::DeinitialiseClass, 0x10000,
                       sizeof(AAnimationBreakpointSound), 4);
