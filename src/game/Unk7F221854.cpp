#include <new>
#include "game/TUnk7F2220F8.h"


TUnk7F221854::TUnk7F221854()
{
    m_uiCount = 0;
    m_uiUnk2 = 0;
    m_vUnk10 = TVector4::VEC_ZERO;
    m_iUnk24 = 0;
    m_iUnk28 = 0;
}

TUnk7F221854::~TUnk7F221854() {}

void TUnk7F221854::SetUnk24(TINT a_iValue)
{
    m_iUnk24 = a_iValue;
    m_iUnk20 = 0;
}

void TUnk7F221854::SetCount(TINT a_iCount)
{
    TUINT16 uiCount = a_iCount;
    m_uiCount = uiCount;
    if (m_uiUnk2 > uiCount)
        m_uiUnk2 = uiCount;
}

TINT TUnk7F221854::Unk7F2220B4(TINT a_iCount) { return a_iCount * 4; }
TUINT16 TUnk7F221854::GetCount() { return m_uiCount; }
TINT TUnk7F221854::Unk7F2220C4() { return 0; }
void TUnk7F221854::SetUnk2(TUINT16 a_uiValue) { m_uiUnk2 = a_uiValue; }
TFLOAT TUnk7F221854::Unk7F2220D4() { return 1.0f / 90000.0f; }
void TUnk7F221854::Unk7F2220E0(TFLOAT, TFLOAT) {}
TINT TUnk7F221854::Unk7F2220E4() { return 0; }
TINT TUnk7F221854::Unk7F2220EC() { return 0; }
void TUnk7F221854::Unk7F2220F4() {}

void TUnk7F221854::Reset() { SetCount(0); }

TBOOL TUnk7F221854::Unk7F222014() { return IsVisible(&m_vUnk10, 7.0f); }

extern "C" TFLOAT fn_7F312518(TFLOAT a_fValue);
extern "C" TFLOAT fn_7F312390(TFLOAT a_fValue);

template <class T, class P>
TArray<T *> TParticlePageArray<T, P>::ms_oPool(10, 0);

TUnk7F2220F8::TUnk7F2220F8()
{
    m_uiCount = 0;
    TUnk7F2220F8::Reset();
}

TUnk7F2220F8::~TUnk7F2220F8()
{
    m_oColours.SetPageCount(0);
    m_oAges.SetPageCount(0);
    m_oPositions.SetPageCount(0);
}

void TUnk7F2220F8::Reset()
{
    SetCount(0);
    m_uiUnk2 = 0;
    m_fUnk60 = 0.2f;
    m_fUnk64 = 10.0f;
    m_fUnk68 = 2.0f;
    m_iUnk20 = 0;
}

void TUnk7F2220F8::Unk7F22474C(TFLOAT a_fA, TFLOAT a_fB)
{
    m_fUnk68 = a_fA;
    m_fUnk64 = a_fB;
}

// Cuts the corners of a closed four-point polygon by a_fT, in place; a_iMode
// picks which point the cut starts from (one pass of corner cutting).
void Unk7F221E00(TINT a_iMode, TVector2 *a_pA, TVector2 *a_pB, TVector2 *a_pC, TVector2 *a_pD, TFLOAT a_fT)
{
    if (a_iMode == 0 && a_fT == 0.0f)
        return;
    TVector2 vA;
    vA = *a_pA;
    TVector2 vC;
    vC = *a_pC;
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

void TUnk7F2220F8::SetCount(TINT a_iCount)
{
    TUINT16 uiCount = a_iCount;
    m_uiCount = uiCount;
    if (!m_oPositions.SetPageCount(m_oPositions.PagesFor(uiCount)))
        m_uiCount = m_oPositions.m_oPages.Size() << g_iPageShiftVec4;
    if (!m_oAges.SetPageCount(m_oAges.PagesFor(m_uiCount)))
        m_uiCount = m_oAges.m_oPages.Size() << g_iPageShiftFloat;
    if (!m_oColours.SetPageCount(m_oColours.PagesFor(m_uiCount)))
        m_uiCount = m_oColours.m_oPages.Size() << g_iPageShiftColour;
    if (m_uiUnk2 > m_uiCount)
        m_uiUnk2 = m_uiCount;
}

// Places every particle on a spiral around the emitter.
TBOOL TUnk7F2220F8::Unk14()
{
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oPositions[i] = m_vUnk10;
        TFLOAT fIndex = i;
        m_oPositions[i].y -= fIndex;
        m_oPositions[i].x += fn_7F312518(fIndex);
        m_oPositions[i].z += fn_7F312390(fIndex);
        m_oAges[i] = 0.8f;
        TUINT uiColour = 0x7F7FE57F;
        m_oColours[i] = uiColour;
    }
    return TTRUE;
}

extern const TFLOAT g_fHalfPi __asm__("lbl_801984CC");
extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");
extern const TFLOAT g_fOneOverPi __asm__("lbl_801984D4");
extern const TFLOAT g_fOneOverTwoPi __asm__("lbl_801984D8");

void Unk7F221C08(TUINT *a_puiQuarter, TFLOAT *a_pfFraction, TFLOAT a_fAngle)
{
    if (a_fAngle == 0.0f) {
        *a_puiQuarter = 0;
        *a_pfFraction = 0.0f;
        return;
    }
    TFLOAT fWrapped = a_fAngle;
    if (!(a_fAngle >= 0.0f)) {
        TUINT uiTurns = (TUINT)(-a_fAngle * g_fOneOverTwoPi + 1.0f);
        fWrapped = g_fTwoPi * (TFLOAT)uiTurns + a_fAngle;
    } else if (!(a_fAngle < g_fTwoPi)) {
        TUINT uiTurns = (TUINT)(a_fAngle * g_fOneOverTwoPi);
        fWrapped = a_fAngle - g_fTwoPi * (TFLOAT)uiTurns;
    }
    if (fWrapped >= g_fTwoPi || !(fWrapped >= 0.0f))
        fWrapped = 0.0f;
    TUINT uiQuarter = (TUINT)((fWrapped + fWrapped) * g_fOneOverPi);
    *a_puiQuarter = uiQuarter;
    TFLOAT fFraction = ((fWrapped - (TFLOAT)uiQuarter * g_fHalfPi) + (fWrapped - (TFLOAT)uiQuarter * g_fHalfPi)) * g_fOneOverPi;
    *a_pfFraction = fFraction;
    if (!(fFraction < 1.0f))
        *a_pfFraction = 0.9999f;
}

// The corners are in the order (left, top), (right, top), (left, bottom),
// (right, bottom) of the frame's rectangle in the sheet.
void TUnk7F221854::GetFrameUVs(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3, TUINT a_uiFrame, TINT a_iLayout)
{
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
            a_pUV0->Set(0.0f, 1.0f);
            a_pUV1->Set(0.5f, 1.0f);
            a_pUV2->Set(0.0f, 0.5f);
            a_pUV3->Set(0.5f, 0.5f);
            break;
        case 1:
            a_pUV0->Set(0.5f, 1.0f);
            a_pUV1->Set(1.0f, 1.0f);
            a_pUV2->Set(0.5f, 0.5f);
            a_pUV3->Set(1.0f, 0.5f);
            break;
        case 2:
            a_pUV0->Set(0.0f, 0.5f);
            a_pUV1->Set(0.5f, 0.5f);
            a_pUV2->Set(0.0f, 0.0f);
            a_pUV3->Set(0.5f, 0.0f);
            break;
        case 3:
            a_pUV0->Set(0.5f, 0.5f);
            a_pUV1->Set(1.0f, 0.5f);
            a_pUV2->Set(0.5f, 0.0f);
            a_pUV3->Set(1.0f, 0.0f);
            break;
        }
        break;
    case 3: {
        TFLOAT fLeft = (TFLOAT)(a_uiFrame & 3) * 0.25f;
        TFLOAT fTop = (TFLOAT)(a_uiFrame >> 2) * 0.25f;
        a_pUV0->Set(fLeft, fTop + 0.25f);
        a_pUV1->Set(fLeft + 0.25f, fTop + 0.25f);
        a_pUV2->Set(fLeft, fTop);
        a_pUV3->Set(fLeft + 0.25f, fTop);
        break;
    }
    case 4: {
        TFLOAT fLeft = (TFLOAT)(a_uiFrame % 7) * (1.0f / 7.0f);
        TFLOAT fTop = (TFLOAT)(a_uiFrame / 7) * (1.0f / 7.0f);
        a_pUV0->Set(fLeft, fTop + 1.0f / 7.0f);
        a_pUV1->Set(fLeft + 1.0f / 7.0f, fTop + 1.0f / 7.0f);
        a_pUV2->Set(fLeft, fTop);
        a_pUV3->Set(fLeft + 1.0f / 7.0f, fTop);
        break;
    }
    }
}
