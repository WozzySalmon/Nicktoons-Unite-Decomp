#ifndef GAME_ALINEARPAIR_H
#define GAME_ALINEARPAIR_H

#include "toshi/Defines.h"

// A pair of animated values (0x14 bytes): two values at 0 and 4, its vtable
// pointer at 8 and two speeds at 0xC and 0x10. The base object's vtable
// _vt.13AAnimatedPair has the inline destructor AAnimatedPair::~AAnimatedPair in slot 1,
// __pure_virtual in slot 2 and AAnimatedPair::Reset in slot 3. The derived object's
// vtable is lbl_800A07C8, with ALinearPair::Update in slot 2. The code is in
// game/AAnimatedPair.cpp and game/ALinearPair.cpp.
class AAnimatedPair {
public:
    AAnimatedPair();

    // TSTRIPPED: the copies written in the file with the vtable are dropped
    // (the original has none).
    TFLOAT GetValue1() const TSTRIPPED;
    TFLOAT GetValue2() const TSTRIPPED;

    TFLOAT m_fValue1; // 0x0
    TFLOAT m_fValue2; // 0x4

    virtual ~AAnimatedPair() {} // slot 1, vtable pointer at 0x8
    virtual void Update(TFLOAT a_fDelta) = 0; // slot 2: __pure_virtual in the base vtable
    virtual void Reset(); // slot 3
};

inline TFLOAT AAnimatedPair::GetValue1() const { return m_fValue1; }
inline TFLOAT AAnimatedPair::GetValue2() const { return m_fValue2; }

class ALinearPair : public AAnimatedPair {
public:
    ALinearPair();
    ALinearPair(TFLOAT a_fSpeed1, TFLOAT a_fSpeed2);
    void Update(TFLOAT a_fDelta); // slot 2 override
    void Set(TFLOAT a_fFirst, TFLOAT a_fSecond);
    TFLOAT GetSpeed1() const;

    TFLOAT m_fSpeed1;  // 0xC
    TFLOAT m_fSpeed2; // 0x10
};

#endif
