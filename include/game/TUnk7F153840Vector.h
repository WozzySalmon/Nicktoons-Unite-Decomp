#ifndef GAME_TUNK7F153840VECTOR_H
#define GAME_TUNK7F153840VECTOR_H

#include "toshi/T2DynamicVectorData.h"

class TClass;

// A vector of class pointers (a T2DynamicVector<const TClass *> instance,
// written out like the travelator unit's other vectors). Its functions are
// in game/Unk7F1522BC.cpp, except IsEmpty, which is in game/APropTrigger.cpp.
class TUnk7F153840Vector : public T2DynamicVectorData {
public:
    TUnk7F153840Vector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2DynamicVectorData(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(const TClass *))
    {
    }

    void Clear();
    const TClass **Data() { return (const TClass **)m_poElements; }

    virtual ~TUnk7F153840Vector()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(const TClass *));
        else
            m_poElements = TNULL;
    }

    void PushBack(const TClass *const &a_rValue);
    TINT Size() const;
    // Emitted in the trigger's unit (game/APropTrigger.cpp), its first user.
    TBOOL IsEmpty() const;
    using T2GenericDynamicVector::m_poElements;
};

#endif
