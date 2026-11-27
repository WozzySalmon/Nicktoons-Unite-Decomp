// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAnimationBreakpointDebug: the TClass object, GetClass, the functions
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

class AAnimationBreakpointDebug {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointDebug() __asm__("fn_7F025E54");

    TUINT8 m_aUnk[0x8];
};

TClass *AAnimationBreakpointDebug::GetClass() const { return &ms_oClass; }
TObject *AAnimationBreakpointDebug::CreateTObject() { return (TObject *)new AAnimationBreakpointDebug(); }
TObject *AAnimationBreakpointDebug::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAnimationBreakpointDebug(); }
void AAnimationBreakpointDebug::InitialiseClass() {}
void AAnimationBreakpointDebug::DeinitialiseClass() {}
TClass AAnimationBreakpointDebug::ms_oClass("AAnimationBreakpointDebug", &AAnimationBreakpoint::ms_oClass, AAnimationBreakpointDebug::CreateTObject, AAnimationBreakpointDebug::CreateTObjectInPlace,
                       AAnimationBreakpointDebug::InitialiseClass, AAnimationBreakpointDebug::DeinitialiseClass, 0x10000,
                       sizeof(AAnimationBreakpointDebug), 4);
