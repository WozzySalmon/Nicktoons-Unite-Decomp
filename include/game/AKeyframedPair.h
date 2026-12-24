#ifndef GAME_AKEYFRAMEDPAIR_H
#define GAME_AKEYFRAMEDPAIR_H

#include "game/ALinearPair.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"

extern T2GlobalAllocator g_oGlobalAllocator;

// A pair in the animated value's vector. Its T2DynamicVector copy is
// compiled in another unit; the template copies this unit needs are
// Clear (fn_7F088208) and the vtable lbl_80056008 (game/AParticleMarker.cpp
// emits the vtable; Clear is in game/ACleftMarkers.cpp).
struct TUnk7F1F6A94 {
    TFLOAT m_fFirst;
    TFLOAT m_fSecond;
};

// The template's Clear copy lives in another unit (game/ACleftMarkers.cpp).

// A 0x30-byte animated value: a vector of pairs, a cycle duration, the
// elapsed time and the current index. Its vtable is lbl_800A0720.
class AKeyframedPair : public AAnimatedPair {
public:
    AKeyframedPair(TFLOAT a_fDuration);
    virtual ~AKeyframedPair();

    void SetElapsed(TFLOAT a_fElapsed);
    void Add(TFLOAT a_fFirst, TFLOAT a_fSecond);
    void SetIndex(TINT a_iIndex);
    virtual void Update(TFLOAT a_fDelta); // slot 2

    T2DynamicVector<TUnk7F1F6A94> m_oVector; // 0xC
    TFLOAT m_fDuration;                      // 0x24
    TFLOAT m_fElapsed;                       // 0x28
    TINT m_iIndex;                           // 0x2C
};

// Inline: written after the templates in its own file and inlined into
// ARandomKeyframedPair's destructor.
inline AKeyframedPair::~AKeyframedPair() {}

// Random-order variant of the same value: vtable lbl_800A0770.
class ARandomKeyframedPair : public AKeyframedPair {
public:
    ARandomKeyframedPair(TFLOAT a_fDuration);
    virtual ~ARandomKeyframedPair();

    virtual void Update(TFLOAT a_fDelta); // slot 2
};

#endif
