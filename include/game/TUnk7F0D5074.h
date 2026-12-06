#ifndef GAME_TUNK7F0D5074_H
#define GAME_TUNK7F0D5074_H

#include "game/TUnk7F14E150.h"
#include "toshi/T2Allocator.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/Defines.h"

// The array at 0x230: Unk7F0D5074 returns the count at 0x8 and the entries
// start at the pointer at 0x10. Its code is in src/game/AJellyFish.cpp; the
// constructor calls the generic dynamic vector's constructor.
class TUnk7F0D5074 : public T2GenericDynamicVector {
public:
    TUnk7F0D5074(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2GenericDynamicVector(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(TUnk7F14E150))
    {
    }

    virtual ~TUnk7F0D5074()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(TUnk7F14E150));
        else
            m_poElements = TNULL;
    }

    TINT Unk7F0D5074();
    TUnk7F14E150 *GetEntries() TSTRIPPED;
    void Clear();
    void PushBack(const TUnk7F14E150 &a_rEntry);
};

inline TUnk7F14E150 *TUnk7F0D5074::GetEntries() { return m_pEntries; }

#endif
