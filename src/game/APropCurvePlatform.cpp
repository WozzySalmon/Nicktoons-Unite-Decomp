// Unit 0x7F14C7E8-0x7F14D7EC (will be game/APropCurvePlatform.cpp):
// APropCurvePlatform (include/game/APropCurvePlatform.h).

#include <new>
#include "game/APropCurvePlatform.h"
#include "game/TUnk7F14E150.h"
#include "toshi/Unk7F28ED54.h"

void Unk7F28FEE8(TVector4 &a_rOut, const TVector4 &a_rP0, const TVector4 &a_rP1,
                 const TVector4 &a_rP2, const TVector4 &a_rP3, TFLOAT a_fT)
    __asm__("fn_7F28FEE8");

extern TINT g_iUnk80195BE0 __asm__("lbl_80195BE0");

TDEFINE_CLASS(APropCurvePlatform, APropPlatform, 0x10000, 16);

APropCurvePlatform::APropCurvePlatform()
{
    m_vUnk260 = TVector4::VEC_ZERO;
    m_iUnk270 = 0;
    m_iUnk174 = 0;
    m_iUnk178 = 1;
    m_fUnk190 = 1.0f;
}

APropCurvePlatform::~APropCurvePlatform()
{
}

void APropCurvePlatform::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(&a_rObject);
    pEntity->Unk7F084650(static_cast<TObject *>(this), 0x58, a_pUnk);
}

void APropCurvePlatform::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk170 != 1)
        return;

    TUnk7F0D5074 *pEntries = &m_oEntries;
    if (pEntries->Unk7F0D5074() <= 1)
        return;
    if (m_iUnk194 >= pEntries->Unk7F0D5074())
        return;

    if (m_iUnk198 != 0)
        return;

    if (m_iUnk174 == 1 && m_iUnk194 >= pEntries->Unk7F0D5074() - 1) {
        Unk7F084118(m_vUnk180);
        m_iUnk194 = m_iUnk198;
    }

    if (m_iUnk194 < pEntries->Unk7F0D5074() - 2 && pEntries->Unk7F0D5074() > 2) {
        m_oUnk1B0 = pEntries->m_pEntries[m_iUnk194].m_oUnk10;
        m_iUnk194++;
        m_vUnk260 = pEntries->m_pEntries[m_iUnk194].m_oUnk10;
        m_oUnk1C0 = pEntries->m_pEntries[m_iUnk194 + 1].m_oUnk10;
    } else {
        if (m_iUnk194 < pEntries->Unk7F0D5074() - 1) {
            m_oUnk1B0 = pEntries->m_pEntries[m_iUnk194].m_oUnk10;
            m_iUnk194++;
            m_oUnk1C0 = pEntries->m_pEntries[m_iUnk194].m_oUnk10;
            m_vUnk260 = TVector4::VEC_ZERO;
        }
    }

    TVector4 v1 = m_oUnk1B0;
    TVector4 v2 = m_vUnk260;
    TVector4 v3 = m_oUnk1C0;
    Unk90(v1, v2, v3, a_fDeltaTime);
}

void APropCurvePlatform::Unk90(const TVector4 &a_rPos1, const TVector4 &a_rPos2,
                               const TVector4 &a_rPos3, TFLOAT a_fDeltaTime)
{
    m_iUnk198 = 1;
    TVector4 vPos = m_vTranslation;
    TVector4 vDir = vPos - a_rPos1;
    TVector4 vClosest;
    if (vDir.Magnitude() > 1e-5f)
        vClosest = a_rPos1;
    else
        vClosest = vPos;

    if (m_iUnk270 == 0) {
        if (!m_vUnk260.IsEqual(TVector4::VEC_ZERO)) {
            Unk7F14FEEC(vClosest, m_vUnk260, &m_vUnk1E0, m_fUnk190);
            TFLOAT fStep = (TFLOAT)(m_iUnk1F4 / 3);
            TVector4 vStart = m_vUnk260 - m_vUnk1E0 * fStep;
            TVector4 vScaled;
            vScaled.Multiply(m_vUnk1E0, a_fDeltaTime);
            TBOOL bDone = Unk7F15000C(TUnk7F15000C(vClosest),
                                      TUnk7F15000C(vStart),
                                      &vScaled, a_fDeltaTime);
            Unk7F084118(vPos);
            if (bDone != 0) {
                m_iUnk1F0 = m_iUnk270;
                m_iUnk270 = 1;
            }
        } else {
            TVector4 vMid = m_oUnk1C0;
            Unk7F14FEEC(vClosest, vMid, &m_vUnk1E0, m_fUnk190);
            TVector4 vScaled;
            vScaled.Multiply(m_vUnk1E0, a_fDeltaTime);
            TBOOL bDone = Unk7F15000C(TUnk7F15000C(vClosest),
                                      m_oUnk1C0, &vScaled, a_fDeltaTime);
            Unk7F084118(vPos);
            if (bDone != 0)
                m_iUnk198 = 0;
        }
    } else {
        TINT iCount = g_iUnk80195BE0;
        g_iUnk80195BE0 = iCount + 1;
        TFLOAT fInc = (TFLOAT)iCount * (m_fUnk190 * 0.5f) * a_fDeltaTime;
        if (fInc >= 1.0f)
            fInc = 1.0f;

        TBOOL bMoved = !m_vTranslation.IsEqual(a_rPos1);
        TVector4 vStart;
        if (bMoved) {
            vStart = vPos;
            m_iUnk1F0 = bMoved;
            TFLOAT fStep = (TFLOAT)(m_iUnk1F4 / 3);
            vStart = m_vUnk260 - m_vUnk1E0 * fStep;
        } else {
            vStart = vPos;
            Unk7F14FEEC(a_rPos1, m_vUnk260, &m_vUnk1E0, m_fUnk190);
            m_iUnk1F0 = bMoved;
            TFLOAT fStep = (TFLOAT)(m_iUnk1F4 / 3);
            vStart = m_vUnk260 - m_vUnk1E0 * fStep;
        }

        Unk7F14FEEC(a_rPos1, m_vUnk260, &m_vUnk1E0, m_fUnk190);
        m_iUnk1F0 = 0;
        TFLOAT fStep = (TFLOAT)(m_iUnk1F4 / 3);
        TVector4 vEnd = m_vUnk260 + m_vUnk1E0 * fStep;
        TBOOL bDone = Unk91(&vStart, &m_vUnk260, &vEnd, &vPos, fInc);
        Unk7F084118(vPos);
        if (bDone != 0) {
            m_iUnk270 = 0;
            m_iUnk198 = 0;
            g_iUnk80195BE0 = 1;
        }
    }
}

TBOOL APropCurvePlatform::Unk91(TVector4 *a_pPos0, TVector4 *a_pPos1, TVector4 *a_pPos2,
                                 TVector4 *a_pOut, TFLOAT a_fDeltaTime)
{
    TFLOAT fScale = 0.8f;
    TVector4 v1 = *a_pPos1 - *a_pPos0;
    v1.Multiply(fScale);
    TVector4 v2 = *a_pPos2 - *a_pPos1;
    v2.Multiply(fScale);
    Unk7F28FEE8(*a_pOut, *a_pPos0, v1, v2, *a_pPos2, a_fDeltaTime);

    if (a_pPos2->x <= a_pPos0->x) {
        if (a_pOut->x <= a_pPos2->x)
            a_pOut->x = a_pPos2->x;
        m_iUnk1D4 = 1;
    } else {
        if (a_pOut->x >= a_pPos2->x) {
            a_pOut->x = a_pPos2->x;
            m_iUnk1D4 = 1;
        }
    }
    if (a_pPos2->y <= a_pPos0->y) {
        if (a_pOut->y <= a_pPos2->y)
            a_pOut->y = a_pPos2->y;
        m_iUnk1D8 = 1;
    } else {
        if (a_pOut->y >= a_pPos2->y) {
            a_pOut->y = a_pPos2->y;
            m_iUnk1D8 = 1;
        }
    }
    if (a_pPos2->z <= a_pPos0->z) {
        if (a_pOut->z <= a_pPos2->z)
            a_pOut->z = a_pPos2->z;
        m_iUnk1DC = 1;
    } else {
        if (a_pOut->z >= a_pPos2->z) {
            a_pOut->z = a_pPos2->z;
            m_iUnk1DC = 1;
        }
    }

    if (m_iUnk1D4 == 1 && m_iUnk1D8 == 1 && m_iUnk1DC == 1) {
        Unk7F150388();
        m_iUnk1F0 = 0;
        return 1;
    }
    return 0;
}
