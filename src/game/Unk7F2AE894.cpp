// Unit 0x7F2AE894-0x7F2AE940: TUnk7F2AE894 (include/game/TUnk7F2AE894.h),
// the abstract base of the GUI renderer.

#include <new>
#include "game/TUnk7F2AE894.h"
#include "toshi/TMemory.h"

TUnk7F2AE894::TUnk7F2AE894()
{
}

TUnk7F2AE894::~TUnk7F2AE894()
{
}

void TUnk7F2AE894::SetTransform(const T2GUITransform &a_rTransform)
{
    m_oTransform = a_rTransform;
}

void TUnk7F2AE894::Unk11(TINT a_iUnk)
{
    m_iUnk18 = a_iUnk;
}
