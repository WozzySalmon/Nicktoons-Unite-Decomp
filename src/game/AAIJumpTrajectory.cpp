// game/AAIJumpTrajectory.cpp (0x7F1ACA78-0x7F1AD0C0): a box with a list of names
// and the trajectory helper AAIJumpTrajectory. AIMoveGoal_t's reset after it is
// in game/AIMoveGoal_t.cpp.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc" (TRenderName.h's "" and "[ERROR]" message, then the two HAL
// names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/ALevelArea.h"
#include "game/AAIJumpTrajectory.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderContext.h"

TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088");

void ALevelArea::Init(const TVector3 *a_pCentre, const TVector3 *a_pHalfExtents, const TCHAR *const *a_ppNames,
                        TINT a_iNumNames)
{
    m_oCentre = *a_pCentre;
    m_oHalfExtents = *a_pHalfExtents;
    m_oNames.Clear();
    for (TINT i = 0; i < a_iNumNames; i++) {
        TString8 oName(a_ppNames[i], TNULL);
        m_oNames.PushBack(oName);
    }
}

TBOOL ALevelArea::TouchesPoint(const TVector3 *a_pPoint)
{
    TBOOL bResult = TFALSE;
    if (ContainsPoint(*a_pPoint) || IntersectsSphere(*(const TSphere *)a_pPoint))
        bResult = TTRUE;
    return bResult;
}

AStringStack *ALevelArea::GetNames()
{
    return &m_oNames;
}

void *AStringStack::Back()
{
    return (TUINT8 *)Blocks()[(m_iCount - 1) / m_iBlockItems] + ((m_iCount - 1) % m_iBlockItems) * m_iItemSize;
}

void AStringStack::PushBack(const TString8 &a_rString)
{
    Push();
    void *pSlot = Back();
    if (pSlot != TNULL)
        new (pSlot) TString8(a_rString, TNULL);
}

AAIJumpTrajectory::AAIJumpTrajectory()
{
    m_vHalfGravity = TVector4::VEC_ZERO;
    m_vStartVelocity = TVector4::VEC_ZERO;
    m_vStart = TVector4::VEC_ZERO;
    m_fDuration = 0.0f;
    m_fTimeScale = 1.0f;
    m_iActive = 0;
}

AAIJumpTrajectory::AAIJumpTrajectory(TVector4 &a_rOut, const TVector4 &a_rStart, const TVector4 &a_rEnd, TFLOAT a_fValue)
{
    m_vHalfGravity = TVector4::VEC_ZERO;
    m_vStartVelocity = TVector4::VEC_ZERO;
    m_vStart = TVector4::VEC_ZERO;
    m_fDuration = 0.0f;
    m_fTimeScale = 1.0f;
    m_iActive = 0;
    Create(a_rOut, a_rStart, a_rEnd, a_fValue);
}

AAIJumpTrajectory::~AAIJumpTrajectory()
{
}

void AAIJumpTrajectory::Create(TVector4 &a_rOut, const TVector4 &a_rStart, const TVector4 &a_rEnd, TFLOAT a_fValue)
{
    m_fTime = 0.0f;
    TFLOAT fA = a_rOut.y * (a_rStart.y - a_fValue);
    TFLOAT fB = a_rOut.y * (a_rEnd.y - a_fValue);
    TFLOAT fUp = Unk7F312088(fA);
    TFLOAT fDown = Unk7F312088(fB);
    m_fDuration = (1.0f / a_rOut.y) * (fUp + fDown);
    m_vHalfGravity.y = a_rOut.y;
    m_vStartVelocity.y = Unk7F312088(a_rOut.y * (a_rStart.y - a_fValue)) * -2.0f;
    TFLOAT fInvTime = 1.0f / m_fDuration;
    m_vStartVelocity.x = fInvTime * (a_rEnd.x - a_rStart.x);
    m_vStartVelocity.z = fInvTime * (a_rEnd.z - a_rStart.z);
    m_vStart = a_rStart;
    m_fTime = m_fDuration;
    TVector4 vPos;
    GetPosition(vPos, 0.0f);
    vPos.Substract(a_rEnd);
    m_fTime = 0.0f;
    m_iActive = 1;
}

TBOOL AAIJumpTrajectory::Update(TFLOAT a_fDeltaTime)
{
    m_fTime = m_fTime + a_fDeltaTime * m_fTimeScale;
    return m_fTime <= m_fDuration;
}

void AAIJumpTrajectory::GetPosition(TVector4 &a_rOut, TFLOAT a_fValue)
{
    TFLOAT fTime = m_fTime + a_fValue;
    if (fTime > m_fDuration)
        fTime = m_fDuration;
    a_rOut = m_vHalfGravity * (fTime * fTime) + m_vStartVelocity * fTime + m_vStart;
}
