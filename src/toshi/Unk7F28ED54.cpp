// Unit 0x7F28ED54-0x7F28EFB8: TUnk7F28ED54, a curve through four points
// (include/toshi/Unk7F28ED54.h).

#include <new>
#include "toshi/Unk7F28ED54.h"
#include "toshi/TMemory.h"

// In game/Unk7F28F5D8.cpp: the point at a_fT, and the curve's length.
void HermitePosition(TVector4 &a_rOut, const TVector4 &a_rP0, const TVector4 &a_rP1, const TVector4 &a_rP2,
                 const TVector4 &a_rP3, TFLOAT a_fT) __asm__("HermitePosition__5TMathR8TVector4RC8TVector4N32f");
TFLOAT fn_7F29015C(const TVector4 &a_rP0, const TVector4 &a_rP1, const TVector4 &a_rP2,
                   const TVector4 &a_rP3) __asm__("HermiteLength__5TMathRC8TVector4N31");

TUnk7F28ED54::TUnk7F28ED54()
{
    m_oP0 = TVector4::VEC_ZERO;
    m_oP1 = TVector4::VEC_ZERO;
    m_oP2 = TVector4::VEC_ZERO;
    m_oP3 = TVector4::VEC_ZERO;
    m_fLength = -1.0f;
    m_fInvLength = -1.0f;
}

TUnk7F28ED54::~TUnk7F28ED54()
{
}

void TUnk7F28ED54::Set(const TVector4 &a_rP0, const TVector4 &a_rP1, const TVector4 &a_rP2, const TVector4 &a_rP3)
{
    m_oP0 = a_rP0;
    m_oP2 = a_rP2;
    m_oP1 = a_rP1;
    m_oP3 = a_rP3;
    UpdateLength();
}

TVector4 TUnk7F28ED54::GetPoint(TFLOAT a_fT) const
{
    TVector4 vResult;
    HermitePosition(vResult, m_oP0, m_oP1, m_oP2, m_oP3, a_fT);
    return vResult;
}

void TUnk7F28ED54::UpdateLength()
{
    m_fLength = fn_7F29015C(m_oP0, m_oP1, m_oP2, m_oP3);
    m_fInvLength = 1.0f / m_fLength;
}
