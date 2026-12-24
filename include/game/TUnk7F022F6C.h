#ifndef GAME_TUNK7F022F6C_H
#define GAME_TUNK7F022F6C_H

#include "toshi/T2Allocator.h"
#include "toshi/T2DataVector.h"
#include "toshi/T2SortedVector.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"
#include "game/AAnimationBreakpoint.h"

class PProperties;
class TSkeleton;
class TString8;

// The model's skeleton as AModelInstance::Unk7F05BBAC hands it out (a
// TSkeleton; the named animations only pass it on).
class TUnk7F05BBAC {
public:
    TINT m_aUnk[0x40 / 4];
};

// The play settings of a named animation (0x14 bytes): the blend-in and
// blend-out times (0.3 each), the weight and the speed (1.0 each) and the
// loop flag. The game keeps a default one in lbl_800E8B40 (this unit's
// static initialiser makes it); the powerup maker sets the fourth float and
// the trailing word.
class TUnk7F023748 {
public:
    TUnk7F023748();

    TVector4 m_oVec; // 0x0
    TINT m_iUnk10;   // 0x10
};

// The order of the breakpoints of a named animation: by time.
struct TUnk7F022F6CSort {
    TINT operator()(AAnimationBreakpoint *const &a_rpFirst, AAnimationBreakpoint *const &a_rpSecond) const
    {
        return Unk7F28FD20(a_rpFirst->m_fTime - a_rpSecond->m_fTime);
    }
};

// The 0x48-byte named animation (OpenBarnyard's ANamedAnimation, without the
// transition set): built by fn_7F022F6C (its constructor takes an allocator)
// and filled by fn_7F02338C from a "NamedAnimation" property block, or by
// fn_7F02322C from a name. ANamedAnimationSet keeps them by name. The code
// is in game/Unk7F022F6C.cpp.
class TUnk7F022F6C {
public:
    typedef T2SortedVector<AAnimationBreakpoint *, T2DataVector<AAnimationBreakpoint *>, TUnk7F022F6CSort>
        BreakpointList;

    TUnk7F022F6C(T2Allocator *a_pAllocator);
    // fn_7F022FFC, renamed: a destructor can't carry an __asm__ name.
    ~TUnk7F022F6C();
    // Fills in the animation of the sequence a_pString names (the exported
    // name) in the skeleton, with the settings a_rVec; returns 1 on success.
    TBOOL Create(TPString8 *a_pString, TUnk7F05BBAC *a_pObj, const TUnk7F023748 &a_rVec);
    // AWalkerShockwave passes its animation to this function when it is placed.
    void Unk7F0246C8(TFLOAT a_fUnk) __asm__("Unk7F0246C8__12TUnk7F02496Cf");
    // Gives the animation the name "null" and no sequence (fn_7F02312C).
    TBOOL CreateNull();
    // Reads the "NamedAnimation" properties (fn_7F02338C).
    TBOOL CreateFromProperties(const PProperties *a_pProperties, TSkeleton *a_pSkeleton);
    // Makes room for a_iCount breakpoints (fn_7F0235A8) and for two more
    // (fn_7F0235CC).
    void ReserveBreakpoints(TINT a_iCount);
    void GrowBreakpoints();
    // Adds the breakpoint to this named animation, in time order (the
    // second argument isn't used).
    void AddBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnused);
    TFLOAT Unk7F024674() __asm__("Unk7F024674__12TUnk7F02496C");
    TFLOAT Unk7F02470C() __asm__("Unk7F02470C__12TUnk7F02496C");
    // Lists the sound breakpoints (the original linker left it out; only its
    // text is in .rodata).
    void ListBreakpoints() TSTRIPPED;

    TPString8 m_oExportedName;       // 0x0
    TPString8 m_oName;               // 0x4
    TINT16 m_iUnk8;                  // 0x8: the sequence number, -1 if none
    TINT m_iUnkC;                    // 0xC: 1 if the sequence is an overlay
    TINT m_iUnk10;                   // 0x10: "Static"
    TINT m_iUnk14;                   // 0x14: "Loop"
    TFLOAT m_fUnk18;                 // 0x18: the blend-out time
    TFLOAT m_fUnk1C;                 // 0x1C: the blend-in time
    TFLOAT m_fUnk20;                 // 0x20: the weight
    TFLOAT m_fUnk24;                 // 0x24: the speed
    TFLOAT m_fUnk28;                 // 0x28: the animation's duration, read by APropGoddard's timer
    T2Allocator *m_pUnk2C;           // 0x2C
    BreakpointList m_oBreakpoints;   // 0x30
    TINT m_iUnk44;                   // 0x44
};

#endif
