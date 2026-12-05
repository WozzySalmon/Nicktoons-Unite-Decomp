#include <new>
#include "game/TUnk7F229F98.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"

inline void TUnk7F229F98::ClearState()
{
    m_uiUnk2 = 0;
    m_uiHead = 0;
    m_uiTail = 0;
    m_iUnk20 = 0;
    m_usUnk74 = 0;
    m_usUnk76 = 0;
    m_usFlags = 0;
    m_iUnk84 = 0;
}

// --- "bone_ribbon_particles" --------------------------------------------------

TUnk7F229810::TUnk7F229810()
{
    m_pModel = TNULL;
    m_iBone = -1;
}

TUnk7F229810::~TUnk7F229810() {}

void TUnk7F229810::Unk12()
{
    m_pModel = TNULL;
    m_iBone = -1;
    TUnk7F229A0C::Unk12();
}

void TUnk7F229810::Reset()
{
    m_pModel = TNULL;
    m_iBone = -1;
    TUnk7F229A0C::Reset();
}

void TUnk7F229810::SetBone(AModelInstance *a_pModel, TINT a_iBone)
{
    m_pModel = a_pModel;
    m_iBone = a_iBone;
}

// Moves the ribbon's head to the bone, pointing along the bone's z axis.
TBOOL TUnk7F229810::Unk14(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_pModel->Unk7F05C25C(m_iBone, oMatrix);
    m_vUnk10 = *(TVector4 *)&oMatrix.m_f41;
    m_vDirection = *(TVector4 *)&oMatrix.m_f31;
    return TUnk7F229A0C::Unk14(a_fDeltaTime);
}

TBOOL TUnk7F229810::IsType(const TString8 &a_rName) { return a_rName.Compare("bone_ribbon_particles") == 0; }

TUnk7F221854 *TUnk7F229810::Create() { return new TUnk7F229810(); }

TINT TUnk7F229810::GetType() { return 10; }

// --- "interp_ribbon_particles" ------------------------------------------------

TUnk7F229A0C::TUnk7F229A0C()
{
    m_vDirection = TVector4::VEC_NEGY;
    m_fInterval = 0.0f;
    m_fTime = 0.0f;
    m_iLastPoint = -1;
    m_uiCount = 0;
    TUnk7F229A0C::Reset();
}

TUnk7F229A0C::~TUnk7F229A0C() {}

void TUnk7F229A0C::Unk12()
{
    m_fInterval = 0.0f;
    m_iLastPoint = -1;
    m_fTime = 0.0f;
    TUnk7F229F98::Unk12();
}

void TUnk7F229A0C::Reset()
{
    m_fInterval = 0.0f;
    m_iLastPoint = -1;
    m_fTime = 0.0f;
    TUnk7F229F98::Reset();
}

void TUnk7F229A0C::Finish()
{
    TUnk7F229F98::Finish();
    m_fInterval = 0.0f;
}

void TUnk7F229A0C::SetInterval(TFLOAT a_fInterval) { m_fInterval = a_fInterval; }

void TUnk7F229A0C::SetInterpFlag(TINT a_usFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_usInterpFlags |= a_usFlag;
    else
        m_usInterpFlags &= ~a_usFlag;
}

// Every m_fInterval seconds adds points from the last one to the emitter,
// blending position, direction and age between them.
TBOOL TUnk7F229A0C::Unk14(TFLOAT a_fDeltaTime)
{
    if (m_fInterval != 0.0f) {
        m_fTime += a_fDeltaTime;
        TUINT uiSteps = m_fTime / m_fInterval;
        if (uiSteps != 0) {
            if (m_iLastPoint < 0 || uiSteps == 1) {
                m_iLastPoint = AddPoint(m_vUnk10, m_vDirection);
            } else {
                TVector4 &rLastPos = m_oPositions[m_iLastPoint];
                TVector4 &rLastDir = m_oDirections[m_iLastPoint];
                TFLOAT fLastAge = m_oAges[m_iLastPoint];
                TVector4 vStart;
                TVector4 vEnd;
                TVector4 vOffset;
                if (m_usInterpFlags & 1) {
                    vEnd = m_vUnk10;
                    vOffset.Multiply(m_vDirection, 2.0f * m_fWidth);
                    vEnd.Add(vOffset);
                    vStart.Multiply(rLastDir, 2.0f);
                    vStart.Add(rLastPos);
                }
                TFLOAT fStep = 1.0f / uiSteps;
                TFLOAT fT = fStep;
                for (TUINT i = 0; i < uiSteps; i++) {
                    TVector4 vPos;
                    TVector4 vDir;
                    vDir.Lerp4(rLastDir, m_vDirection, fT);
                    vDir.Normalise();
                    if (m_usInterpFlags & 1) {
                        vPos.Lerp4(vStart, vEnd, fT);
                        vOffset.Multiply(vDir, 2.0f * m_fWidth);
                        vPos.Substract(vOffset);
                    } else {
                        vPos.Lerp4(rLastPos, m_vUnk10, fT);
                    }
                    m_iLastPoint = AddPoint(vPos, vDir);
                    if (m_iLastPoint > 0)
                        m_oAges[m_iLastPoint] = TMath::Lerp(fLastAge, 1.0f, fT);
                    fT += fStep;
                }
            }
            m_fTime -= uiSteps * m_fInterval;
        }
    }
    return TUnk7F229F98::Unk14(a_fDeltaTime);
}

TBOOL TUnk7F229A0C::IsType(const TString8 &a_rName) { return a_rName.Compare("interp_ribbon_particles") == 0; }

TUnk7F221854 *TUnk7F229A0C::Create() { return new TUnk7F229A0C(); }

TINT TUnk7F229A0C::GetType() { return 30; }

// --- "ribbon_particles" -------------------------------------------------------

TUnk7F229F98::TUnk7F229F98()
    : m_oPositions(4, 10), m_oDirections(4, 10), m_oAges(4, 10)
{
    m_uiHead = 0;
    m_uiTail = 0;
    m_uiCapacity = 0;
    m_usUnk74 = 0;
    m_usUnk76 = 0;
    m_iUnk84 = 0;
    m_uiCount = 0;
    m_fAgeRate = 0.4f;
    m_fWidth = 0.2f;
    m_usFlags = 1;
    m_uiColour = 0xFFFFFF00;
    m_fUnk80 = 1.0f;
    TUnk7F229F98::Reset();
}

TUnk7F229F98::~TUnk7F229F98() {}

void TUnk7F229F98::SetCount(TINT a_iCount)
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
    m_uiUnk2 = 0;
}

// Ages the points from the tail to the head; the first one still alive
// becomes the tail. TFALSE once a finished ribbon has no points left.
TBOOL TUnk7F229F98::Unk14(TFLOAT a_fDeltaTime)
{
    TBOOL bFound = TFALSE;
    TFLOAT fAge = a_fDeltaTime * m_fAgeRate;
    if (m_uiHead >= m_uiTail) {
        for (TUINT i = m_uiTail; i <= m_uiHead; i++) {
            if (m_oAges[i] <= 0.0f)
                continue;
            m_oAges[i] -= fAge;
            if (!(m_oAges[i] > 0.0f)) {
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
            if (!(m_oAges[i] > 0.0f)) {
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
            if (!(m_oAges[i] > 0.0f)) {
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
    m_uiUnk2 = m_uiCount;
    if (m_iUnk84 == 1 && m_uiUnk2 == 0)
        return TFALSE;
    return TTRUE;
}

void TUnk7F229F98::Unk12()
{
    for (TUINT i = 0; i < m_uiCapacity; i++)
        m_oAges[i] = 0.0f;
    ClearState();
}

void TUnk7F229F98::Reset()
{
    SetCount(0);
    ClearState();
}

TINT TUnk7F229F98::AddPoint(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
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

void TUnk7F229F98::SetFlag(TUINT16 a_usFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_usFlags |= a_usFlag;
    else
        m_usFlags &= ~a_usFlag;
}

// Writes the ribbon as a strip: two vertices per point, faded in over the
// first m_usUnk74 points and out over the last m_usUnk76.
void TUnk7F229F98::Unk15()
{
    if (m_uiUnk2 <= 1)
        return;
    TINT iDone = 0;
    TINT iFlip = 0;
    TINT iPoint = 0;
    TUINT uiVertsLeft = Unk7F2220B4(m_uiUnk2);
    TUnk7F221854Batch *pBatch;
    while (!iDone && (pBatch = Unk7F21E884(g_pUnk7F221854View, uiVertsLeft, Unk7F2220B4(2), m_iUnk24)) != TNULL) {
        TUINT uiVerts = pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices;
        if (uiVerts >= uiVertsLeft) {
            uiVerts = uiVertsLeft;
            iDone = 1;
        }
        TINT iPairs = uiVerts >> 1;
        if (iPairs <= 1)
            return;
        TUINT8 uiR = m_uiColour >> 24;
        TUINT8 uiG = m_uiColour >> 16;
        TUINT8 uiB = m_uiColour >> 8;
        uiVertsLeft -= uiVerts;
        for (TUINT16 j = 0; j < iPairs; j++) {
            TINT iVertex = j << 1;
            TINT iVertex1 = iVertex + 1;
            if (iFlip == 0) {
                pBatch->m_pUVs[iVertex].Set(0.0f, 1.0f);
                pBatch->m_pUVs[iVertex1].Set(0.0f, 0.0f);
            } else {
                pBatch->m_pUVs[iVertex].Set(1.0f, 1.0f);
                pBatch->m_pUVs[iVertex1].Set(1.0f, 0.0f);
            }
            iFlip ^= 1;
            TUINT uiIndex = iPoint + m_uiTail;
            if (uiIndex > m_uiCapacity - 1)
                uiIndex -= m_uiCapacity;
            TFLOAT fAlpha = 1.0f;
            TINT iFadeIn = m_usUnk74;
            if (iPoint < iFadeIn)
                fAlpha = TMath::Lerp(0.0f, 1.0f, (TFLOAT)iPoint / (TFLOAT)iFadeIn);
            TINT iFadeOut = m_usUnk76;
            TINT iCount = m_uiUnk2;
            if (iPoint + iFadeOut > iCount) {
                TFLOAT fFade = TMath::Lerp(1.0f, 0.0f, ((TFLOAT)iPoint + 1.0f + (TFLOAT)iFadeOut - (TFLOAT)iCount) / (TFLOAT)iFadeOut);
                if (!(fFade >= fAlpha))
                    fAlpha = fFade;
            }
            if (m_usFlags & 1) {
                if (!(m_oAges[uiIndex] >= fAlpha))
                    fAlpha = m_oAges[uiIndex];
            }
            TUINT32 uiColour = (uiR << 24) | (uiG << 16) | (uiB << 8) | (TINT)(m_fUnk80 * (fAlpha * 255.0f));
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
                    TVector3 &rOut = pBatch->m_pPositions[iVertex1];
                    rOut.x = pDir->x + rPos.x;
                    rOut.y = pDir->y + rPos.y;
                    rOut.z = pDir->z + rPos.z;
                } else {
                    vSide.Multiply(*pDir, 2.0f);
                    TVector3 &rOut = pBatch->m_pPositions[iVertex1];
                    rOut.x = vSide.x + rPos.x;
                    rOut.y = vSide.y + rPos.y;
                    rOut.z = vSide.z + rPos.z;
                }
            } else {
                vSide.x = -pDir->x;
                vSide.y = -pDir->y;
                vSide.z = -pDir->z;
                vSide.w = pDir->w;
                TVector3 &rOut0 = pBatch->m_pPositions[iVertex];
                rOut0.x = vSide.x + rPos.x;
                rOut0.y = vSide.y + rPos.y;
                rOut0.z = vSide.z + rPos.z;
                TVector3 &rOut1 = pBatch->m_pPositions[iVertex1];
                rOut1.x = pDir->x + rPos.x;
                rOut1.y = pDir->y + rPos.y;
                rOut1.z = pDir->z + rPos.z;
            }
            iPoint++;
        }
        pBatch->SetIndex(0, 0);
        TUINT16 uiVertex = 0;
        for (TUINT16 k = 0; k < iPairs; k++) {
            TUINT16 uiFirst = k * 2;
            pBatch->SetIndex(uiFirst + 1, uiFirst);
            uiVertex = uiFirst + 1;
            pBatch->SetIndex(uiVertex + 1, uiVertex);
        }
        pBatch->SetIndex(uiVertex + 2, uiVertex);
        iPoint--;
        uiVertsLeft += 2;
        pBatch->Unk7F21BF6C(uiVerts, uiVerts + 2);
    }
}

void TUnk7F229F98::SetUnk80(TFLOAT a_fUnk) { m_fUnk80 = a_fUnk; }

void TUnk7F229F98::Finish() { m_iUnk84 = 1; }

void TUnk7F229F98::SetPosition(TINT a_iIndex, const TVector4 &a_rPosition) { m_oPositions[a_iIndex] = a_rPosition; }

TFLOAT TUnk7F229F98::GetAge(TINT a_iIndex) { return m_oAges[a_iIndex]; }

void TUnk7F229F98::SetAge(TINT a_iIndex, TFLOAT a_fAge) { m_oAges[a_iIndex] = a_fAge; }

TUINT TUnk7F229F98::GetIndex(TUINT a_uiOffset)
{
    TUINT uiIndex = m_uiTail + a_uiOffset;
    if (uiIndex > m_uiCapacity)
        uiIndex -= m_uiCapacity;
    return uiIndex;
}
