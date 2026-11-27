// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAnimationBreakpointAnimation: the TClass object, GetClass, the functions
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

class AAnimationBreakpointAnimation {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointAnimation() __asm__("fn_7F025AF8");

    TUINT8 m_aUnk[0x14];
};

TClass *AAnimationBreakpointAnimation::GetClass() const { return &ms_oClass; }
TObject *AAnimationBreakpointAnimation::CreateTObject() { return (TObject *)new AAnimationBreakpointAnimation(); }
TObject *AAnimationBreakpointAnimation::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAnimationBreakpointAnimation(); }
void AAnimationBreakpointAnimation::InitialiseClass() {}
void AAnimationBreakpointAnimation::DeinitialiseClass() {}
TClass AAnimationBreakpointAnimation::ms_oClass("AAnimationBreakpointAnimation", &AAnimationBreakpoint::ms_oClass, AAnimationBreakpointAnimation::CreateTObject, AAnimationBreakpointAnimation::CreateTObjectInPlace,
                       AAnimationBreakpointAnimation::InitialiseClass, AAnimationBreakpointAnimation::DeinitialiseClass, 0x10000,
                       sizeof(AAnimationBreakpointAnimation), 4);
