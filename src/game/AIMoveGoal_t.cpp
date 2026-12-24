// game/AIMoveGoal_t.cpp (0x7F1AD0C0-0x7F1AD1B8): AIMoveGoal_t's reset, with
// the static vector it resets the goal to.

#include <new>
#include "game/AIMoveGoal.h"

const TVector4 &AIMoveGoal_t::GetGoal() const
{
}

static TVector4 s_vUnkGoal(0.0f, -10000.0f, 0.0f, -10000.0f);

void AIMoveGoal_t::Reset()
{
    m_vGoal = s_vUnkGoal;
    m_vFacing = TVector4::VEC_ZERO;
    m_iUnk20 = 1;
    m_eMoveType = 3;
    m_fRadius = 0.0f;
}
