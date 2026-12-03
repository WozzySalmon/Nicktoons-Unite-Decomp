#ifndef GAME_TUNK7F1F6A24_H
#define GAME_TUNK7F1F6A24_H

#include "game/TUnk7F1F6E64.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"

extern T2GlobalAllocator lbl_80197624;

// A pair in the animated value's vector. Its T2DynamicVector copy is
// compiled in another unit; the template copies this unit needs are
// Clear (fn_7F088208) and the vtable lbl_80056008 (game/Unk7F08ADB0.cpp
// emits the vtable; Clear is in game/Unk7F0873E0.cpp).
struct TUnk7F1F6A94 {
    TFLOAT m_fFirst;
    TFLOAT m_fSecond;
};

// The template's Clear copy lives in another unit (game/Unk7F0873E0.cpp).
template <> void T2DynamicVector<TUnk7F1F6A94>::Clear();

// A 0x30-byte animated value: a vector of pairs, a cycle duration, the
// elapsed time and the current index. Its vtable is lbl_800A0720.
class TUnk7F1F6A24 : public TUnk7F1F69B8 {
public:
    TUnk7F1F6A24(TFLOAT a_fDuration);
    virtual ~TUnk7F1F6A24();

    void SetElapsed(TFLOAT a_fElapsed);
    void Add(TFLOAT a_fFirst, TFLOAT a_fSecond);
    void SetIndex(TINT a_iIndex);
    virtual void Unk7F1F6ED4(TFLOAT a_fDelta); // slot 2

    T2DynamicVector<TUnk7F1F6A94> m_oVector; // 0xC
    TFLOAT m_fDuration;                      // 0x24
    TFLOAT m_fElapsed;                       // 0x28
    TINT m_iIndex;                           // 0x2C
};

// Random-order variant of the same value: vtable lbl_800A0770.
class TUnk7F1F6C94 : public TUnk7F1F6A24 {
public:
    TUnk7F1F6C94(TFLOAT a_fDuration);
    virtual ~TUnk7F1F6C94();

    virtual void Unk7F1F6ED4(TFLOAT a_fDelta); // slot 2
};

#endif
