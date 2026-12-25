// Unit 0x7F28ED54-0x7F28EFB8: ACurve, a curve through four points
// (include/toshi/ACurve.h).

#include <new>
#include "toshi/ACurve.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"


ACurve::ACurve()
{
    m_oP0 = TVector4::VEC_ZERO;
    m_oP1 = TVector4::VEC_ZERO;
    m_oP2 = TVector4::VEC_ZERO;
    m_oP3 = TVector4::VEC_ZERO;
    m_fLength = -1.0f;
    m_fInvLength = -1.0f;
}

ACurve::~ACurve()
{
}

void ACurve::Set(const TVector4 &a_rP0, const TVector4 &a_rP1, const TVector4 &a_rP2, const TVector4 &a_rP3)
{
    m_oP0 = a_rP0;
    m_oP2 = a_rP2;
    m_oP1 = a_rP1;
    m_oP3 = a_rP3;
    UpdateLength();
}

TVector4 ACurve::GetPoint(TFLOAT a_fT) const
{
    TVector4 vResult;
    TMath::HermitePosition(vResult, m_oP0, m_oP1, m_oP2, m_oP3, a_fT);
    return vResult;
}

void ACurve::UpdateLength()
{
    m_fLength = TMath::HermiteLength(m_oP0, m_oP1, m_oP2, m_oP3);
    m_fInvLength = 1.0f / m_fLength;
}
