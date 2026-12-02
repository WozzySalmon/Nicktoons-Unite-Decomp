#include <new>
#include "game/ARandom.h"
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

TBOOL TUnk7F221854::IsVisible(const TVector4 *a_pCentre, TFLOAT a_fRadius)
{
    TUnk7F221854View *pView = g_pUnk7F221854View;
    TUINT uiCount = pView->m_uiPlaneCount;
    TVector4 *pPlanes = pView->m_aPlanes;
    if (!pPlanes)
        return TFALSE;
    for (TUINT i = 0; i < uiCount; i++) {
        TVector4 &rPlane = pPlanes[i];
        if (rPlane.x * a_pCentre->x + rPlane.y * a_pCentre->y + rPlane.z * a_pCentre->z - rPlane.w < -a_fRadius)
            return TFALSE;
    }
    return TTRUE;
}

TBOOL TUnk7F221854::Unk7F222014() { return IsVisible(&m_vUnk10, 7.0f); }

extern "C" TFLOAT fn_7F312518(TFLOAT a_fValue);
extern "C" TFLOAT fn_7F312390(TFLOAT a_fValue);

template <class T, class P>
TArray<T *> TParticlePageArray<T, P>::ms_oPool(10, 0);

// Makes the three arrays hold pages for m_uiCount particles; the count is cut
// to what the pool could supply.
inline void TUnk7F2220F8::AllocatePages()
{
    if (!m_oPositions.SetPageCount(m_oPositions.PagesFor(m_uiCount)))
        m_uiCount = m_oPositions.m_oPages.Size() << g_iPageShiftVec4;
    if (!m_oAges.SetPageCount(m_oAges.PagesFor(m_uiCount)))
        m_uiCount = m_oAges.m_oPages.Size() << g_iPageShiftFloat;
    if (!m_oColours.SetPageCount(m_oColours.PagesFor(m_uiCount)))
        m_uiCount = m_oColours.m_oPages.Size() << g_iPageShiftColour;
}

TUnk7F2220F8::TUnk7F2220F8()
{
    m_uiCount = 0;
    TUnk7F2220F8::Reset();
}

TUnk7F2220F8::~TUnk7F2220F8() {}

void TUnk7F2220F8::Reset()
{
    SetCount(0);
    m_uiUnk2 = 0;
    m_fUnk60 = 0.2f;
    m_fUnk64 = 10.0f;
    m_fUnk68 = 2.0f;
    m_iUnk20 = 0;
}

void TUnk7F2220F8::Unk7F2220E0(TFLOAT a_fA, TFLOAT a_fB)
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
    m_uiCount = a_iCount;
    AllocatePages();
    if (m_uiUnk2 > m_uiCount)
        m_uiUnk2 = m_uiCount;
}

// Gives every particle a random age, the emitter position and a white colour.
void TUnk7F2220F8::Unk12()
{
    AllocatePages();
    TRandom &rRandom = ARandom::ms_pSingleton->m_oRandom;
    for (TUINT i = 0; i < m_uiCount; i++) {
        m_oAges[i] = 1.0f - rRandom.GetFloat() * 0.3f;
        m_oPositions[i] = m_vUnk10;
        m_oColours[i] = -1;
    }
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


// Writes one quad per particle into the render batches.
void TUnk7F2220F8::Unk15()
{
    if (m_uiUnk2 == 0)
        return;
    TUINT uiBytesLeft = (m_uiUnk2 & 0x3FFF) << 2;
    TUINT i = 0;
    TINT iFrame = 0;
    TINT iDone = 0;
    do {
        TUnk7F221854Batch *pBatch = Unk7F21E884(g_pUnk7F221854View, uiBytesLeft, Unk7F2220B4(1), m_iUnk24);
        if (!pBatch) {
            iDone = 1;
            continue;
        }
        TINT iQuads = ((pBatch->m_pRange->m_uiEnd - pBatch->m_uiStart) >> 2) & 0x3FFF;
        if (iQuads == 0)
            return;
        if (iQuads + (TINT)i >= (TINT)m_uiUnk2) {
            iQuads = m_uiUnk2 - i;
            iDone = 1;
        }
        TINT iBytes = iQuads * 4;
        uiBytesLeft = (TUINT16)(uiBytesLeft - (TUINT16)iBytes);
        if (iQuads > 0) {
            TINT iVertex = 0, iVertex1 = 1, iVertex2 = 2, iVertex3 = 3;
            TINT iRemaining = iQuads;
            do {
                TINT iMode = m_iUnk20;
                switch (iMode) {
                case 0:
                    break;
                case 1:
                    if (!(m_oAges[i] <= 0.0f))
                        iFrame = (TUINT)(m_oAges[i] * 2.9f);
                    else
                        iFrame = 0;
                    break;
                case 2:
                    iFrame = i & 3;
                    break;
                case 3:
                    if (!(m_oAges[i] <= 0.0f))
                        iFrame = (TUINT)(m_oAges[i] * 15.9f);
                    else
                        iFrame = 0;
                    break;
                case 4: {
                    TFLOAT fOne = 1.0f;
                    TFLOAT fStep = (1.0f - m_oAges[i]) * 4.0f;
                    const TFLOAT *pMin = &fOne;
                    if (!(fOne <= fStep))
                        pMin = &fStep;
                    fStep = *pMin;
                    if (!(m_oAges[i] <= 0.0f))
                        iFrame = (TUINT)(fStep * 10.0f);
                    else
                        iFrame = 10;
                    break;
                }
                }
                GetFrameUVs(&pBatch->m_pUVs[iVertex1], &pBatch->m_pUVs[iVertex3], &pBatch->m_pUVs[iVertex], &pBatch->m_pUVs[iVertex2], iFrame, iMode);
                TUINT uiColour = m_oColours[i];
                pBatch->m_pColours[iVertex] = uiColour;
                pBatch->m_pColours[iVertex1] = uiColour;
                pBatch->m_pColours[iVertex2] = uiColour;
                pBatch->m_pColours[iVertex3] = uiColour;
                TFLOAT fSize = (1.0f - m_oAges[i]) * (m_fUnk64 - m_fUnk68) + m_fUnk68;
                TVector4 vCorner0, vCorner1, vCorner2, vCorner3;
                vCorner0.Multiply(g_pUnk7F221854View->m_aCorners[0], fSize);
                vCorner1.Multiply(g_pUnk7F221854View->m_aCorners[2], fSize);
                vCorner2.Multiply(g_pUnk7F221854View->m_aCorners[1], fSize);
                vCorner3.Multiply(g_pUnk7F221854View->m_aCorners[3], fSize);
                TVector4 &rPos = m_oPositions[i];
                i++;
                pBatch->m_pPositions[iVertex].x = vCorner0.x + rPos.x;
                pBatch->m_pPositions[iVertex].y = vCorner0.y + rPos.y;
                pBatch->m_pPositions[iVertex].z = vCorner0.z + rPos.z;
                pBatch->m_pPositions[iVertex1].x = vCorner1.x + rPos.x;
                pBatch->m_pPositions[iVertex1].y = vCorner1.y + rPos.y;
                pBatch->m_pPositions[iVertex1].z = vCorner1.z + rPos.z;
                pBatch->m_pPositions[iVertex2].x = vCorner2.x + rPos.x;
                pBatch->m_pPositions[iVertex2].y = vCorner2.y + rPos.y;
                pBatch->m_pPositions[iVertex2].z = vCorner2.z + rPos.z;
                pBatch->m_pPositions[iVertex3].x = vCorner3.x + rPos.x;
                pBatch->m_pPositions[iVertex3].y = vCorner3.y + rPos.y;
                pBatch->m_pPositions[iVertex3].z = vCorner3.z + rPos.z;
                iVertex += 4;
                iVertex1 += 4;
                iVertex2 += 4;
                iVertex3 += 4;
            } while (--iRemaining != 0);
        }
        Unk7F21BF6C(pBatch, iBytes & 0xFFFC, Unk7F21C12C(pBatch, iQuads));
    } while (!iDone);
}
