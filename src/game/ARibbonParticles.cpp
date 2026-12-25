// Unit 0x7F229F98-END: ARibbonParticles.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ARibbonParticles.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"
#include "game/ARibbonParticlesInline.h"
#include "game/AParticleManager.h"


// --- "ribbon_particles" -------------------------------------------------------

ARibbonParticles::ARibbonParticles()
    : m_oPositions(4, 10), m_oDirections(4, 10), m_oAges(4, 10)
{
    m_uiHead = 0;
    m_uiTail = 0;
    m_uiCapacity = 0;
    m_usTailFadePoints = 0;
    m_usHeadFadePoints = 0;
    m_iFinishing = 0;
    m_uiCount = 0;
    m_fAgeRate = 0.4f;
    m_fWidth = 0.2f;
    m_usFlags = 1;
    m_uiColour = 0xFFFFFF00;
    m_fAlphaScale = 1.0f;
    ARibbonParticles::Reset();
}

ARibbonParticles::~ARibbonParticles() {}

void ARibbonParticles::SetCount(TINT a_iCount)
{
    TUINT16 uiCount = a_iCount;
    m_uiCapacity = uiCount;
    if (!m_oPositions.SetCount(m_uiCapacity))
        m_uiCapacity = (TUINT16)m_oPositions.GetCapacity();
    if (!m_oDirections.SetCount(m_uiCapacity))
        m_uiCapacity = (TUINT16)m_oDirections.GetCapacity();
    if (!m_oAges.SetCount(m_uiCapacity))
        m_uiCapacity = (TUINT16)m_oAges.GetCapacity();
    m_uiCount = 0;
    m_uiRenderCount = 0;
}

// Ages the points from the tail to the head; the first one still alive
// becomes the tail. TFALSE once a finished ribbon has no points left.
TBOOL ARibbonParticles::Update(TFLOAT a_fDeltaTime)
{
    TBOOL bFound = TFALSE;
    TFLOAT fAge = a_fDeltaTime * m_fAgeRate;
    if (m_uiHead >= m_uiTail) {
        for (TUINT i = m_uiTail; i <= m_uiHead; i++) {
            if (m_oAges[i] <= 0.0f)
                continue;
            m_oAges[i] -= fAge;
            if (m_oAges[i] <= 0.0f) {
                m_oAges[i] = 0.0f;
            } else if (!bFound) {
                m_uiTail = i;
                bFound = TTRUE;
            }
        }
    } else {
        for (TUINT i = m_uiTail; i < m_uiCapacity; i++) {
            if (m_oAges[i] <= 0.0f)
                continue;
            m_oAges[i] -= fAge;
            if (m_oAges[i] <= 0.0f) {
                m_oAges[i] = 0.0f;
            } else if (!bFound) {
                m_uiTail = i;
                bFound = TTRUE;
            }
        }
        for (TUINT i = 0; i < m_uiHead; i++) {
            if (m_oAges[i] <= 0.0f)
                continue;
            m_oAges[i] -= fAge;
            if (m_oAges[i] <= 0.0f) {
                m_oAges[i] = 0.0f;
            } else if (!bFound) {
                m_uiTail = i;
                bFound = TTRUE;
            }
        }
    }
    if (!bFound) {
        m_uiCount = bFound;
        m_uiTail = m_uiHead;
    } else {
        TUINT uiCount = (m_uiHead >= m_uiTail) ? m_uiHead - m_uiTail : m_uiCapacity - m_uiTail + m_uiHead;
        m_uiCount = uiCount;
    }
    m_uiRenderCount = m_uiCount;
    if (m_iFinishing == 1 && m_uiRenderCount == 0)
        return TFALSE;
    return TTRUE;
}

void ARibbonParticles::InitParticles()
{
    for (TUINT i = 0; i < m_uiCapacity; i++)
        m_oAges[i] = 0.0f;
    ClearState();
}

void ARibbonParticles::Reset()
{
    SetCount(0);
    ClearState();
}

TINT ARibbonParticles::AddPoint(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
    if (m_uiHead + 1 == m_uiTail || (m_uiTail == 0 && m_uiHead == m_uiCapacity - 1))
        return -1;
    m_oPositions[m_uiHead] = a_rPosition;
    m_oDirections[m_uiHead] = a_rDirection;
    if (!(m_usFlags & 2)) {
        m_oDirections[m_uiHead].Normalise();
        m_oDirections[m_uiHead].Multiply(m_fWidth);
    }
    m_oAges[m_uiHead] = 1.0f;
    TUINT uiPoint = m_uiHead;
    m_uiHead = uiPoint + 1;
    if (m_uiHead >= m_uiCapacity)
        m_uiHead = 0;
    return uiPoint;
}

void ARibbonParticles::SetFlag(TUINT16 a_usFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_usFlags |= a_usFlag;
    else
        m_usFlags &= ~a_usFlag;
}

// Writes the ribbon as a strip: two vertices per point, faded in over the
// first m_usUnk74 points and out over the last m_usUnk76.
void ARibbonParticles::Render()
{
    if (m_uiRenderCount <= 1)
        return;
    TINT iDone = 0;
    TINT iFlip = 0;
    TINT iPoint = 0;
    TUINT uiVertsLeft = GetDataSize(m_uiRenderCount);
    AParticleQuadBatch *pBatch;
    while (!iDone) {
        TINT iMin = GetDataSize(2);
        pBatch = g_pParticleManagerView->GetBatch(uiVertsLeft, iMin, m_pMaterial);
        if (!pBatch)
            break;
        TUINT uiVerts = pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices;
        if (uiVerts >= uiVertsLeft) {
            uiVerts = uiVertsLeft;
            iDone = 1;
        }
        TINT iSize = uiVerts >> 1;
        if (iSize <= 1)
            return;
        TUINT8 uiR = m_uiColour >> 24;
        TUINT8 uiG = m_uiColour >> 16;
        TUINT8 uiB = m_uiColour >> 8;
        uiVertsLeft -= uiVerts;
        TUINT16 j;
        for (j = 0; j < iSize; j++) {
            TINT iVertex = j << 1;
            TINT iVertex1 = iVertex + 1;
            if (iFlip == 0) {
                TVector2 &rUV0 = pBatch->m_pUVs[iVertex];
                rUV0.x = 0.0f;
                rUV0.y = 1.0f;
                TVector2 &rUV1 = pBatch->m_pUVs[iVertex1];
                rUV1.x = 0.0f;
                rUV1.y = 0.0f;
            } else {
                TVector2 &rUV0 = pBatch->m_pUVs[iVertex];
                rUV0.x = 1.0f;
                rUV0.y = 1.0f;
                TVector2 &rUV1 = pBatch->m_pUVs[iVertex1];
                rUV1.x = 1.0f;
                rUV1.y = 0.0f;
            }
            iFlip ^= 1;
            TUINT uiIndex = iPoint + m_uiTail;
            if (uiIndex > m_uiCapacity - 1)
                uiIndex -= m_uiCapacity;
            TFLOAT fAlpha = 1.0f;
            TINT iFadeIn = m_usTailFadePoints;
            if (iPoint < iFadeIn)
                fAlpha = TMath::Lerp(0.0f, 1.0f, (TFLOAT)iPoint / (TFLOAT)iFadeIn);
            TINT iFadeOut = m_usHeadFadePoints;
            TINT iCount = m_uiRenderCount;
            if (iPoint + iFadeOut > iCount) {
                TFLOAT fFade = TMath::Lerp(1.0f, 0.0f, ((TFLOAT)iPoint + 1.0f + (TFLOAT)iFadeOut - (TFLOAT)iCount) / (TFLOAT)iFadeOut);
                if (fFade < fAlpha)
                    fAlpha = fFade;
            }
            if (m_usFlags & 1) {
                if (m_oAges[uiIndex] < fAlpha)
                    fAlpha = m_oAges[uiIndex];
            }
            TFLOAT fValue = fAlpha * 255.0f;
            TINT iAlpha = m_fAlphaScale * fValue;
            TUINT32 uiColour = (uiR << 24) | (uiG << 16) | (uiB << 8) | iAlpha;
            pBatch->m_pColours[iVertex] = uiColour;
            pBatch->m_pColours[iVertex1] = uiColour;
            TVector4 &rPos = m_oPositions[uiIndex];
            const TVector4 *pDir = &m_oDirections[uiIndex];
            TVector4 vSide;
            TVector4 vScaled;
            if (m_usFlags & 8) {
                vScaled = m_oDirections[uiIndex] * m_oAges[uiIndex];
                pDir = &vScaled;
            } else if (m_usFlags & 0x10) {
                vScaled = m_oDirections[uiIndex] * (1.0f - m_oAges[uiIndex]);
                pDir = &vScaled;
            }
            if (m_usFlags & 4) {
                pBatch->m_pPositions[iVertex] = *(TVector3 *)&rPos;
                if (m_usFlags & 2) {
                    pBatch->m_pPositions[iVertex1].Add(pDir->AsVector3(), rPos.AsVector3());
                } else {
                    vSide.Multiply(*pDir, 2.0f);
                    pBatch->m_pPositions[iVertex1].Add(vSide.AsVector3(), rPos.AsVector3());
                }
            } else {
                vSide.Negate3(*pDir);
                pBatch->m_pPositions[iVertex].Add(vSide.AsVector3(), rPos.AsVector3());
                pBatch->m_pPositions[iVertex1].Add(pDir->AsVector3(), rPos.AsVector3());
            }
            iPoint++;
        }
        pBatch->SetStripIndex(0, 0);
        TUINT16 uiVertex = 0;
        for (j = 0; j < iSize; j++) {
            uiVertex = j * 2;
            pBatch->SetStripIndex(uiVertex + 1, uiVertex);
            uiVertex++;
            pBatch->SetStripIndex(uiVertex + 1, uiVertex);
        }
        pBatch->SetStripIndex(uiVertex + 2, uiVertex);
        pBatch->Advance(uiVerts, uiVerts + 2);
        iPoint--;
        uiVertsLeft += 2;
    }
}

void ARibbonParticles::SetAlphaScale(TFLOAT a_fAlphaScale) { m_fAlphaScale = a_fAlphaScale; }

void ARibbonParticles::Finish() { m_iFinishing = 1; }

void ARibbonParticles::SetPosition(TINT a_iIndex, const TVector4 &a_rPosition) { m_oPositions[a_iIndex] = a_rPosition; }

TFLOAT ARibbonParticles::GetAge(TINT a_iIndex) { return m_oAges[a_iIndex]; }

void ARibbonParticles::SetAge(TINT a_iIndex, TFLOAT a_fAge) { m_oAges[a_iIndex] = a_fAge; }

TUINT ARibbonParticles::GetIndex(TUINT a_uiOffset)
{
    TUINT uiIndex = m_uiTail + a_uiOffset;
    if (uiIndex > m_uiCapacity)
        uiIndex -= m_uiCapacity;
    return uiIndex;
}
