// Unit 0x7F2867F0-0x7F2869F8 (was toshi/PPropertyBlock.cpp): PPropertyBlock
// (include/toshi/PPropertyBlock.h), as in OpenBarnyard.

#include <new>
#include "toshi/PPropertyBlock.h"

TDEFINE_CLASS_NORUNTIME(PPropertyBlock, TObject, 0x10000, 1);

// The name starts empty and is assigned (the original compares the two
// pointers first).
PPropertyBlock::PPropertyBlock(const TPString8 &a_rcName, Priority a_ePriority)
{
    m_strName = a_rcName;
    m_ePriority = a_ePriority;
}

PPropertyBlock::~PPropertyBlock()
{
}
