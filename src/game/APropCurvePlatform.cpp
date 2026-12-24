// Unit 0x7F14C7E8-0x7F14D7EC (will be game/APropCurvePlatform.cpp):
// APropCurvePlatform (include/game/APropCurvePlatform.h).

#include <new>
#include "game/APropCurvePlatform.h"
#include "game/TUnk7F14E150.h"
#include "toshi/ACurve.h"

void Unk7F28FEE8(TVector4 &a_rOut, const TVector4 &a_rP0, const TVector4 &a_rP1,
                 const TVector4 &a_rP2, const TVector4 &a_rP3, TFLOAT a_fT) __asm__("HermitePosition__5TMathR8TVector4RC8TVector4N32f");

extern TINT g_iUnk80195BE0 __asm__("lbl_80195BE0");

TDEFINE_CLASS(APropCurvePlatform, APropPlatform, 0x10000, 16);

APropCurvePlatform::APropCurvePlatform()
{
    m_vCurvePoint = TVector4::VEC_ZERO;
    m_iUnk270 = 0;
    m_iLoop = 0;
    m_iSnap = 1;
    m_fUnk190 = 1.0f;
}

APropCurvePlatform::~APropCurvePlatform()
{
}

void APropCurvePlatform::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(&a_rObject);
    pEntity->HandleMessage(static_cast<TObject *>(this), 0x58, a_pUnk);
}

void APropCurvePlatform::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnk170 == 1 && m_oEntries.Size() > 1 && m_iUnk194 < m_oEntries.Size()) {
        if (m_iUnk198 == 0) {
            if (m_iLoop == 1 && m_iUnk194 >= m_oEntries.Size() - 1) {
                SetPosition(m_vUnk1A0);
                m_iUnk194 = 0;
            }

            if (m_iUnk194 < m_oEntries.Size() - 2 && m_oEntries.Size() > 2) {
                m_oUnk1B0 = m_oEntries.Data()[m_iUnk194].m_oUnk10.m_oPos;
                m_vCurvePoint = m_oEntries.Data()[++m_iUnk194].m_oUnk10.m_oPos;
                m_oUnk1C0 = m_oEntries.Data()[m_iUnk194 + 1].m_oUnk10.m_oPos;
            } else if (m_iUnk194 < m_oEntries.Size() - 1) {
                m_oUnk1B0 = m_oEntries.Data()[m_iUnk194].m_oUnk10.m_oPos;
                m_oUnk1C0 = m_oEntries.Data()[++m_iUnk194].m_oUnk10.m_oPos;
                m_vCurvePoint = TVector4::VEC_ZERO;
            }
        }
        Unk90(m_oUnk1B0, m_vCurvePoint, m_oUnk1C0, a_fDeltaTime);
    }
}

void APropCurvePlatform::Unk90(TVector4 a_vPos1, TVector4 a_vPos2, TVector4 a_vPos3,
                               TFLOAT a_fDeltaTime)
{
    m_iUnk198 = 1;
    TVector4 vClosest;
    TVector4 vPos = m_vTranslation;
    TVector4 vDiff = vPos - a_vPos1;
    if (vDiff.Magnitude() <= 1e-5f)
        vClosest = vPos;
    else
        vClosest = a_vPos1;

    if (m_iUnk270 == 0) {
        TBOOL bHasCurve = !(m_vCurvePoint == TVector4::VEC_ZERO);
        if (bHasCurve) {
            GetStep(vClosest, m_vCurvePoint, &m_vUnk1E0, m_fUnk190);
            TFLOAT fStep = (TFLOAT)(m_iUnk1F4 / 3);
            TVector4 vStart = TVector4::VEC_ZERO;
            vStart.x = m_vCurvePoint.x - fStep * m_vUnk1E0.x;
            vStart.y = m_vCurvePoint.y - fStep * m_vUnk1E0.y;
            vStart.z = m_vCurvePoint.z - fStep * m_vUnk1E0.z;
            TBOOL bDone = StepTowards(vClosest, vStart, m_vUnk1E0 * a_fDeltaTime, vPos, m_vUnk180);
            SetPosition(vPos);
            if (bDone) {
                m_iUnk1F0 = 0;
                m_iUnk270 = 1;
            }
        } else {
            GetStep(vClosest, m_oUnk1C0, &m_vUnk1E0, m_fUnk190);
            TBOOL bDone = StepTowards(vClosest, m_oUnk1C0, m_vUnk1E0 * a_fDeltaTime, vPos, m_vUnk180);
            SetPosition(vPos);
            if (bDone)
                m_iUnk198 = 0;
        }
    } else {
        TINT iCount = g_iUnk80195BE0;
        g_iUnk80195BE0 = iCount + 1;
        TFLOAT fT = iCount * 0.5f * m_fUnk190 * a_fDeltaTime;
        if (fT >= 1.0f)
            fT = 1.0f;

        TBOOL bMoved = !(vPos == a_vPos1);
        TVector4 vStart;
        if (bMoved) {
            vStart = vPos;
        } else {
            GetStep(a_vPos1, m_vCurvePoint, &m_vUnk1E0, m_fUnk190);
            m_iUnk1F0 = bMoved;
            TFLOAT fStep = (TFLOAT)(m_iUnk1F4 / 3);
            vStart = TVector4::VEC_ZERO;
            vStart.x = m_vCurvePoint.x - fStep * m_vUnk1E0.x;
            vStart.y = m_vCurvePoint.y - fStep * m_vUnk1E0.y;
            vStart.z = m_vCurvePoint.z - fStep * m_vUnk1E0.z;
        }

        GetStep(m_vCurvePoint, m_oUnk1C0, &m_vUnk1E0, m_fUnk190);
        m_iUnk1F0 = 0;
        TFLOAT fStep = (TFLOAT)(m_iUnk1F4 / 3);
        TVector4 vEnd = TVector4::VEC_ZERO;
        vEnd.x = m_vCurvePoint.x + fStep * m_vUnk1E0.x;
        vEnd.y = m_vCurvePoint.y + fStep * m_vUnk1E0.y;
        vEnd.z = m_vCurvePoint.z + fStep * m_vUnk1E0.z;
        TBOOL bDone = Unk91(vStart, m_vCurvePoint, vEnd, vPos, fT);
        SetPosition(vPos);
        if (bDone) {
            m_iUnk198 = 0;
            m_iUnk270 = 0;
            g_iUnk80195BE0 = 1;
        }
    }
}

TBOOL APropCurvePlatform::Unk91(TVector4 a_vPos0, TVector4 a_vPos1, TVector4 a_vPos2,
                                 TVector4 &a_rOut, TFLOAT a_fDeltaTime)
{
    TFLOAT fScale = 0.8f;
    TVector4 v1 = a_vPos1 - a_vPos0;
    v1 *= fScale;
    TVector4 v2 = a_vPos2 - a_vPos1;
    v2 *= fScale;
    Unk7F28FEE8(a_rOut, a_vPos0, v1, a_vPos2, v2, a_fDeltaTime);

    if (a_vPos2.x > a_vPos0.x) {
        if (a_rOut.x >= a_vPos2.x) {
            a_rOut.x = a_vPos2.x;
            m_iUnk1D4 = 1;
        }
    } else if (a_vPos2.x < a_vPos0.x) {
        if (a_rOut.x <= a_vPos2.x) {
            a_rOut.x = a_vPos2.x;
            m_iUnk1D4 = 1;
        }
    } else {
        m_iUnk1D4 = 1;
    }
    if (a_vPos2.y > a_vPos0.y) {
        if (a_rOut.y >= a_vPos2.y) {
            a_rOut.y = a_vPos2.y;
            m_iUnk1D8 = 1;
        }
    } else if (a_vPos2.y < a_vPos0.y) {
        if (a_rOut.y <= a_vPos2.y) {
            a_rOut.y = a_vPos2.y;
            m_iUnk1D8 = 1;
        }
    } else {
        m_iUnk1D8 = 1;
    }
    if (a_vPos2.z > a_vPos0.z) {
        if (a_rOut.z >= a_vPos2.z) {
            a_rOut.z = a_vPos2.z;
            m_iUnk1DC = 1;
        }
    } else if (a_vPos2.z < a_vPos0.z) {
        if (a_rOut.z <= a_vPos2.z) {
            a_rOut.z = a_vPos2.z;
            m_iUnk1DC = 1;
        }
    } else {
        m_iUnk1DC = 1;
    }

    if (m_iUnk1D4 == 1 && m_iUnk1D8 == 1 && m_iUnk1DC == 1) {
        ResetArrival();
        m_iUnk1F0 = 0;
        return 1;
    }
    return 0;
}
