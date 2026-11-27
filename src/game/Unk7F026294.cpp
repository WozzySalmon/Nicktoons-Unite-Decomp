// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAnimationBreakpointParticles: the TClass object, GetClass, the functions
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

class AAnimationBreakpointParticles {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointParticles() __asm__("fn_7F0263AC");

    TUINT8 m_aUnk[0x1c];
};

TClass *AAnimationBreakpointParticles::GetClass() const { return &ms_oClass; }
TObject *AAnimationBreakpointParticles::CreateTObject() { return (TObject *)new AAnimationBreakpointParticles(); }
TObject *AAnimationBreakpointParticles::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAnimationBreakpointParticles(); }
void AAnimationBreakpointParticles::InitialiseClass() {}
void AAnimationBreakpointParticles::DeinitialiseClass() {}
TClass AAnimationBreakpointParticles::ms_oClass("AAnimationBreakpointParticles", &AAnimationBreakpoint::ms_oClass, AAnimationBreakpointParticles::CreateTObject, AAnimationBreakpointParticles::CreateTObjectInPlace,
                       AAnimationBreakpointParticles::InitialiseClass, AAnimationBreakpointParticles::DeinitialiseClass, 0x10000,
                       sizeof(AAnimationBreakpointParticles), 4);
