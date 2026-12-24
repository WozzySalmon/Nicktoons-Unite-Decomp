#ifndef TOSHI_T2DYNAMICVECTORDATA_H
#define TOSHI_T2DYNAMICVECTORDATA_H

#include "toshi/T2DynamicVector.h"

// The non-polymorphic data part of a dynamic vector. The original's vector
// classes in game/APropTravelator.cpp have a virtual destructor of their own but
// no second vtable store, so they add that destructor to this layout rather
// than deriving from T2DynamicVector<T> (whose destructor is virtual and
// would add a base destructor copy to the object).
class T2DynamicVectorData : public T2GenericDynamicVector {
public:
    T2DynamicVectorData(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize, TINT a_iElementSize)
        : T2GenericDynamicVector(a_pAllocator, a_iInitialSize, a_iGrowSize, a_iElementSize)
    {
    }
};

#endif
