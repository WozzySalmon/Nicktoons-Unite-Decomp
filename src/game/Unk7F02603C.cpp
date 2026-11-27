// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAnimationBreakpointFrame: the TClass object, GetClass, the functions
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

class AAnimationBreakpointFrame {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointFrame() __asm__("fn_7F0260AC");

    TUINT8 m_aUnk[0x8];
};

TClass *AAnimationBreakpointFrame::GetClass() const { return &ms_oClass; }
TObject *AAnimationBreakpointFrame::CreateTObject() { return (TObject *)new AAnimationBreakpointFrame(); }
TObject *AAnimationBreakpointFrame::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAnimationBreakpointFrame(); }
void AAnimationBreakpointFrame::InitialiseClass() {}
void AAnimationBreakpointFrame::DeinitialiseClass() {}
TClass AAnimationBreakpointFrame::ms_oClass("AAnimationBreakpointFrame", &AAnimationBreakpoint::ms_oClass, AAnimationBreakpointFrame::CreateTObject, AAnimationBreakpointFrame::CreateTObjectInPlace,
                       AAnimationBreakpointFrame::InitialiseClass, AAnimationBreakpointFrame::DeinitialiseClass, 0x10000,
                       sizeof(AAnimationBreakpointFrame), 4);
