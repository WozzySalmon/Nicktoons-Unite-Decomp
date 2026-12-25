#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AParticleSystemBase.h"
#include "game/AParticleManager.h"


AParticleSystemBase::AParticleSystemBase()
{
    m_uiCount = 0;
    m_uiRenderCount = 0;
    m_vEmitPosition = TVector4::VEC_ZERO;
    m_pMaterial = TNULL;
    m_iUnk28 = 0;
}

AParticleSystemBase::~AParticleSystemBase() {}


void AParticleSystemBase::SetMaterial(ASysMaterial *a_pMaterial)
{
    m_pMaterial = a_pMaterial;
    m_iUnk20 = 0;
}

void AParticleSystemBase::SetCount(TINT a_iCount)
{
    TUINT16 uiCount = a_iCount;
    m_uiCount = uiCount;
    if (m_uiRenderCount > uiCount)
        m_uiRenderCount = uiCount;
}

// The corners are in the order (left, top), (right, top), (left, bottom),
// (right, bottom) of the frame's rectangle in the sheet. Layout 2 (2x2)
// numbers its frames top right, top left, bottom right, bottom left.
void AParticleSystemBase::GetFrameUVs(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3, TUINT a_uiFrame, TINT a_iLayout)
{
    // One set of variables for the two grid layouts: the conversions are
    // then written straight into them (the original's registers), and the
    // two cases end in the same code, which the compiler merges.
    TFLOAT fLeft;
    TFLOAT fTop;
    TFLOAT fStep;
    switch (a_iLayout) {
    case 0:
        a_pUV0->Set(0.0f, 0.0f);
        a_pUV1->Set(1.0f, 0.0f);
        a_pUV2->Set(0.0f, 1.0f);
        a_pUV3->Set(1.0f, 1.0f);
        break;
    case 1:
        switch (a_uiFrame) {
        case 0:
            a_pUV0->Set(0.0f, 1.0f);
            a_pUV1->Set(1.0f, 1.0f);
            a_pUV2->Set(0.0f, 2.0f / 3.0f);
            a_pUV3->Set(1.0f, 2.0f / 3.0f);
            break;
        case 1:
            a_pUV0->Set(0.0f, 2.0f / 3.0f);
            a_pUV1->Set(1.0f, 2.0f / 3.0f);
            a_pUV2->Set(0.0f, 1.0f / 3.0f);
            a_pUV3->Set(1.0f, 1.0f / 3.0f);
            break;
        case 2:
            a_pUV0->Set(0.0f, 1.0f / 3.0f);
            a_pUV1->Set(1.0f, 1.0f / 3.0f);
            a_pUV2->Set(0.0f, 0.0f);
            a_pUV3->Set(1.0f, 0.0f);
            break;
        }
        break;
    case 2:
        switch (a_uiFrame) {
        case 0:
            a_pUV0->Set(0.5f, 1.0f);
            a_pUV1->Set(1.0f, 1.0f);
            a_pUV2->Set(0.5f, 0.5f);
            a_pUV3->Set(1.0f, 0.5f);
            break;
        case 1:
            a_pUV0->Set(0.0f, 1.0f);
            a_pUV1->Set(0.5f, 1.0f);
            a_pUV2->Set(0.0f, 0.5f);
            a_pUV3->Set(0.5f, 0.5f);
            break;
        case 2:
            a_pUV0->Set(0.5f, 0.5f);
            a_pUV1->Set(1.0f, 0.5f);
            a_pUV2->Set(0.5f, 0.0f);
            a_pUV3->Set(1.0f, 0.0f);
            break;
        case 3:
            a_pUV0->Set(0.0f, 0.5f);
            a_pUV1->Set(0.5f, 0.5f);
            a_pUV2->Set(0.0f, 0.0f);
            a_pUV3->Set(0.5f, 0.0f);
            break;
        }
        break;
    case 3:
        fLeft = (TFLOAT)(a_uiFrame & 3);
        fTop = (TFLOAT)(a_uiFrame >> 2);
        fStep = 0.25f;
        fLeft *= fStep;
        fTop *= fStep;
        a_pUV0->Set(fLeft, fTop + fStep);
        a_pUV1->Set(fLeft + fStep, fTop + fStep);
        a_pUV2->Set(fLeft, fTop);
        a_pUV3->Set(fLeft + fStep, fTop);
        break;
    case 4:
        fLeft = (TFLOAT)(a_uiFrame % 7);
        fTop = (TFLOAT)(a_uiFrame / 7);
        fStep = 1.0f / 7.0f;
        fLeft *= fStep;
        fTop *= fStep;
        a_pUV0->Set(fLeft, fTop + fStep);
        a_pUV1->Set(fLeft + fStep, fTop + fStep);
        a_pUV2->Set(fLeft, fTop);
        a_pUV3->Set(fLeft + fStep, fTop);
        break;
    }
}

extern const TFLOAT g_fHalfPi;
extern const TFLOAT g_fTwoPi;
extern const TFLOAT g_fOneOverPi;
extern const TFLOAT g_fOneOverTwoPi;

void SplitAngle(TUINT *a_puiQuarter, TFLOAT *a_pfFraction, TFLOAT a_fAngle)
{
    if (a_fAngle == 0.0f) {
        *a_puiQuarter = 0;
        *a_pfFraction = 0.0f;
        return;
    }
    TFLOAT fWrapped = a_fAngle;
    if (a_fAngle < 0.0f) {
        TUINT uiTurns = (TUINT)(-a_fAngle * g_fOneOverTwoPi + 1.0f);
        fWrapped = g_fTwoPi * (TFLOAT)uiTurns + a_fAngle;
    } else if (a_fAngle >= g_fTwoPi) {
        TUINT uiTurns = (TUINT)(a_fAngle * g_fOneOverTwoPi);
        fWrapped = a_fAngle - g_fTwoPi * (TFLOAT)uiTurns;
    }
    if (fWrapped >= g_fTwoPi || fWrapped < 0.0f)
        fWrapped = 0.0f;
    TUINT uiQuarter = (TUINT)((fWrapped + fWrapped) * g_fOneOverPi);
    *a_puiQuarter = uiQuarter;
    TFLOAT fFraction = ((fWrapped - (TFLOAT)uiQuarter * g_fHalfPi) + (fWrapped - (TFLOAT)uiQuarter * g_fHalfPi)) * g_fOneOverPi;
    *a_pfFraction = fFraction;
    if (fFraction >= 1.0f)
        *a_pfFraction = 0.9999f;
}


void CutCorners(TUINT a_iMode, TFLOAT a_fT, TVector2 *a_pA, TVector2 *a_pB, TVector2 *a_pC, TVector2 *a_pD);

// Cuts the corners of a closed four-point polygon by a_fT, in place; a_iMode
// picks which point the cut starts from (one pass of corner cutting).
void CutCorners(TUINT a_iMode, TFLOAT a_fT, TVector2 *a_pA, TVector2 *a_pB, TVector2 *a_pC, TVector2 *a_pD)
{
    if (a_iMode == 0 && a_fT == 0.0f)
        return;
    TVector2 vA;
    vA = *a_pA;
    TVector2 vC = *a_pC;
    switch (a_iMode) {
    case 0:
        a_pA->Lerp(vA, *a_pB, a_fT);
        a_pB->Lerp(*a_pB, *a_pD, a_fT);
        a_pD->Lerp(*a_pD, vC, a_fT);
        a_pC->Lerp(vC, vA, a_fT);
        break;
    case 1:
        a_pA->Lerp(*a_pB, *a_pD, a_fT);
        a_pC->Lerp(vA, *a_pB, a_fT);
        a_pB->Lerp(*a_pD, vC, a_fT);
        a_pD->Lerp(vC, vA, a_fT);
        break;
    case 2:
        a_pA->Lerp(*a_pD, vC, a_fT);
        a_pC->Lerp(*a_pB, *a_pD, a_fT);
        a_pD->Lerp(vA, *a_pB, a_fT);
        a_pB->Lerp(vC, vA, a_fT);
        break;
    case 3:
        a_pC->Lerp(*a_pD, vC, a_fT);
        a_pD->Lerp(*a_pB, *a_pD, a_fT);
        a_pB->Lerp(vA, *a_pB, a_fT);
        a_pA->Lerp(vC, vA, a_fT);
        break;
    }
}


void AParticleSystemBase::Reset() { SetCount(0); }

TBOOL AParticleSystemBase::IsInView() { return IsVisible(&m_vEmitPosition, 7.0f); }

TBOOL AParticleSystemBase::IsVisible(const TVector4 *a_pCentre, TFLOAT a_fRadius)
{
    AParticleManager *pView = g_pParticleManagerView;
    TUINT uiCount = pView->m_iPlaneCount;
    TVector4 *pPlanes = pView->m_avWorldPlanes;
    if (!pPlanes)
        return TFALSE;
    for (TUINT i = 0; i < uiCount; i++) {
        TVector4 &rPlane = pPlanes[i];
        if (rPlane.x * a_pCentre->x + rPlane.y * a_pCentre->y + rPlane.z * a_pCentre->z - rPlane.w < -a_fRadius)
            return TFALSE;
    }
    return TTRUE;
}

inline TINT AParticleSystemBase::GetDataSize(TINT a_iCount) { return a_iCount * 4; }
inline TUINT16 AParticleSystemBase::GetCount() { return m_uiCount; }
inline TUINT AParticleSystemBase::GetMinCount() { return 0; }
inline void AParticleSystemBase::SetRenderCount(TUINT a_uiCount) { m_uiRenderCount = a_uiCount; }
inline TFLOAT AParticleSystemBase::GetDistanceFalloff() { return 1.0f / 90000.0f; }
inline void AParticleSystemBase::Unk7F2220E0(TFLOAT, TFLOAT) {}
inline TINT AParticleSystemBase::Unk7F2220E4() { return 0; }
inline void *AParticleSystemBase::CreateSettings() { return TNULL; }
inline void AParticleSystemBase::ApplySettings(void *a_pNode) {}
