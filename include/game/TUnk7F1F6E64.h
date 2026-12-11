#ifndef GAME_TUNK7F1F6E64_H
#define GAME_TUNK7F1F6E64_H

#include "toshi/Defines.h"

// A pair of animated values (0x14 bytes): two values at 0 and 4, its vtable
// pointer at 8 and two speeds at 0xC and 0x10. The base object's vtable
// lbl_800A06E0 has the inline destructor fn_7F1F69F0 in slot 1,
// __pure_virtual in slot 2 and fn_7F1F69DC in slot 3. The derived object's
// vtable is lbl_800A07C8, with fn_7F1F6ED4 in slot 2. The code is in
// game/TUnk7F1F69B8.cpp and game/TUnk7F1F6E64.cpp.
class TUnk7F1F69B8 {
public:
    TUnk7F1F69B8();

    // TSTRIPPED: the copies written in the file with the vtable are dropped
    // (the original has none).
    TFLOAT GetUnk0() const TSTRIPPED;
    TFLOAT GetUnk4() const TSTRIPPED;

    TFLOAT m_fUnk0; // 0x0
    TFLOAT m_fUnk4; // 0x4

    virtual ~TUnk7F1F69B8() {} // slot 1, vtable pointer at 0x8
    virtual void Unk7F1F6ED4(TFLOAT a_fDelta) = 0; // slot 2: __pure_virtual in the base vtable
    virtual void Unk7F1F69DC(); // slot 3
};

inline TFLOAT TUnk7F1F69B8::GetUnk0() const { return m_fUnk0; }
inline TFLOAT TUnk7F1F69B8::GetUnk4() const { return m_fUnk4; }

class TUnk7F1F6E64 : public TUnk7F1F69B8 {
public:
    TUnk7F1F6E64();
    TUnk7F1F6E64(TFLOAT a_fUnk0, TFLOAT a_fUnk4);
    void Unk7F1F6ED4(TFLOAT a_fDelta); // slot 2 override
    void Set(TFLOAT a_fFirst, TFLOAT a_fSecond);
    TFLOAT GetUnkC() const;

    TFLOAT m_fUnkC;  // 0xC
    TFLOAT m_fUnk10; // 0x10
};

#endif
