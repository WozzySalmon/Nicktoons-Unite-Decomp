#ifndef GAME_ANAMEDANIMATION_H
#define GAME_ANAMEDANIMATION_H

#include "toshi/T2Allocator.h"
#include "toshi/T2DataVector.h"
#include "toshi/T2SortedVector.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"
#include "game/AAnimationBreakpoint.h"

class PProperties;
class TSkeleton;
class TString8;

// The model's skeleton as AModelInstance::GetSkeleton hands it out (a
// TSkeleton; the named animations only pass it on).
class TSkeletonView {
public:
    TINT m_aUnk[0x40 / 4];
};

// The play settings of a named animation (0x14 bytes): the blend-in and
// blend-out times (0.3 each), the weight and the speed (1.0 each) and the
// loop flag. The game keeps a default one in g_oDefaultAnimationSettings (this unit's
// static initialiser makes it); the powerup maker sets the fourth float and
// the trailing word.
class ANamedAnimationSettings {
public:
    ANamedAnimationSettings();

    TVector4 m_oVec; // 0x0
    TINT m_iUnk10;   // 0x10
};

// The order of the breakpoints of a named animation: by time.
struct ABreakpointTimeSort {
    TINT operator()(AAnimationBreakpoint *const &a_rpFirst, AAnimationBreakpoint *const &a_rpSecond) const
    {
        return TMath_Compare(a_rpFirst->m_fTime - a_rpSecond->m_fTime);
    }
};

// The 0x48-byte named animation (OpenBarnyard's ANamedAnimation, without the
// transition set): built by ANamedAnimation::ANamedAnimation (its constructor takes an allocator)
// and filled by ANamedAnimation::CreateFromProperties from a "NamedAnimation" property block, or by
// ANamedAnimation::Create from a name. ANamedAnimationSet keeps them by name. The code
// is in game/ANamedAnimation.cpp.
class ANamedAnimation {
public:
    typedef T2SortedVector<AAnimationBreakpoint *, T2DataVector<AAnimationBreakpoint *>, ABreakpointTimeSort>
        BreakpointList;

    ANamedAnimation(T2Allocator *a_pAllocator);
    // Renamed: a destructor can't carry an __asm__ name.
    ~ANamedAnimation();
    // Fills in the animation of the sequence a_pString names (the exported
    // name) in the skeleton, with the settings a_rVec; returns 1 on success.
    TBOOL Create(TPString8 *a_pString, TSkeletonView *a_pObj, const ANamedAnimationSettings &a_rVec);
    // AWalkerShockwave passes its animation to this function when it is placed.
    void SetSpeed(TFLOAT a_fUnk) __asm__("SetSpeed__18AToshiAnimationReff");
    // Gives the animation the name "null" and no sequence.
    TBOOL CreateNull();
    // Reads the "NamedAnimation" properties.
    TBOOL CreateFromProperties(const PProperties *a_pProperties, TSkeleton *a_pSkeleton);
    // Makes room for a_iCount breakpoints and for two more
    // (ANamedAnimation::GrowBreakpoints).
    void ReserveBreakpoints(TINT a_iCount);
    void GrowBreakpoints();
    // Adds the breakpoint to this named animation, in time order (the
    // second argument isn't used).
    void AddBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnused);
    TFLOAT GetDuration() __asm__("GetDuration__18AToshiAnimationRef");
    TFLOAT GetTime() __asm__("GetTime__18AToshiAnimationRef");
    // Lists the sound breakpoints (the original linker left it out; only its
    // text is in .rodata).
    void ListBreakpoints() TSTRIPPED;

    TPString8 m_oExportedName;       // 0x0
    TPString8 m_oName;               // 0x4
    TINT16 m_iSequence;                  // 0x8: the sequence number, -1 if none
    TINT m_iOverlay;                    // 0xC: 1 if the sequence is an overlay
    TINT m_iStatic;                   // 0x10: "Static"
    TINT m_iLoop;                   // 0x14: "Loop"
    TFLOAT m_fBlendOut;                 // 0x18: the blend-out time
    TFLOAT m_fBlendIn;                 // 0x1C: the blend-in time
    TFLOAT m_fWeight;                 // 0x20: the weight
    TFLOAT m_fSpeed;                 // 0x24: the speed
    TFLOAT m_fDuration;                 // 0x28: the animation's duration, read by APropGoddard's timer
    T2Allocator *m_pAllocator;           // 0x2C
    BreakpointList m_oBreakpoints;   // 0x30
    TINT m_iOwnedBySet;                   // 0x44
};

#endif
