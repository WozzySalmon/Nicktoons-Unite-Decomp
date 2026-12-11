// Unit 0x7F1E28BC-0x7F1E3154: TUnk7F1E28BC (include/game/TUnk7F1E28BC.h), the
// shrink ray's effect: beams from the ray's target to nearby characters.
#include <new>
#include "game/TUnk7F20EFA4.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F1E28BC.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk80195D14.h"

extern TPString8 lbl_8019711C __asm__("lbl_8019711C");

TUnk7F1E28BC::TUnk7F1E28BC()
{
    m_iState = 0;
}

TUnk7F1E28BC::~TUnk7F1E28BC()
{
}

void TUnk7F1E28BC::Unk7F1E2990(const TVector4 &a_rTarget)
{
    if (m_iState != 1) {
        m_iCount = 0;
        m_fUnk2CC = 0.0f;
        m_fUnk2C8 = g_pUnk80195B1C->m_pUnkC->m_fUnk11C;
        m_vTarget = a_rTarget;
        m_iState = 1;
    }
}

void TUnk7F1E28BC::Unk7F1E29F0(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 0:
        break;
    case 1:
        Unk7F1E2B10(a_fDeltaTime);
        m_fUnk2C8 -= a_fDeltaTime;
        if (!(m_fUnk2C8 >= 0.0f))
            m_fUnk2C8 = 0.0f;
        if (!(m_fUnk2C8 > 0.0f) && !(m_fUnk2CC > 0.0f)) {
            Unk7F1E2F08();
            m_iState = 0;
        }
        break;
    }
    for (TINT i = 0; i < 4; i++) {
        TUnk7F1E30B4 *pBeam = &m_aoBeams[i];
        TBOOL bActive = pBeam->m_oBeam.m_iUnk78 != 0;
        if (bActive == TTRUE) {
            TVector4 vStart = Unk7F1E3000(i);
            pBeam->m_oBeam.m_vUnk40.x = vStart.x;
            pBeam->m_oBeam.m_vUnk40.y = vStart.y;
            pBeam->m_oBeam.m_vUnk40.z = vStart.z;
            pBeam->m_oBeam.m_vUnk40.w = vStart.w;
            TVector4 vEnd = Unk7F1E2F14(i);
            pBeam->m_oBeam.Unk7F1DF154(vEnd, a_fDeltaTime);
        }
    }
}

void TUnk7F1E28BC::Unk7F1E2B10(TFLOAT a_fDeltaTime)
{
    m_fUnk2CC -= a_fDeltaTime;
    if (!(m_fUnk2CC > 0.0f)) {
        m_fUnk2CC = 0.0f;
        if (Unk7F1E2B98(m_iCount == 0 ? 1 : 2) == TTRUE) {
            m_fUnk2CC = g_pUnk80195B1C->m_pUnkC->m_fUnk120;
            m_fUnk2C8 = g_pUnk80195B1C->m_pUnkC->m_fUnk11C;
        }
    }
}

TBOOL TUnk7F1E28BC::Unk7F1E2B98(TINT a_iMax)
{
    TUnk7F1E28BCCandidate aoCandidates[4];
    TINT iFound = 0;
    if (m_iCount == 0) {
        aoCandidates[0].m_iIndex = -1;
        aoCandidates[0].m_vPos = m_vTarget;
        iFound = 1;
    } else {
        TINT iFree = (1 << m_iCount) - 1;
        for (TINT i = 0; i < m_iCount; i++) {
            if (m_aoBeams[i].m_iUnkA0 >= 0)
                iFree &= ~(1 << m_aoBeams[i].m_iUnkA0);
        }
        if (iFree == 0)
            return TFALSE;
        iFound = 0;
        for (TINT i = 0; i < m_iCount; i++) {
            TINT iBit = 1 << i;
            if (iFree & iBit) {
                aoCandidates[iFound].m_iIndex = i;
                aoCandidates[iFound].m_vPos = Unk7F1E3000(i);
                iFound++;
            }
        }
    }

    TINT iPlayers = 0xF;
    for (TINT k = 0; k <= 3; k++) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(k);
        TBOOL bUsed = TFALSE;
        for (TINT j = 0; j < m_iCount; j++) {
            if (m_aoBeams[j].m_pUnkA4 == pPlayer)
                bUsed = TTRUE;
        }
        if (bUsed)
            iPlayers &= ~(1 << k);
    }

    TBOOL bStarted = TFALSE;
    for (TINT e = 0; e < iFound; e++) {
        TINT iAdded = 0;
        for (TINT k = 0; k <= 3; k++) {
            TINT iBit = 1 << k;
            if (iPlayers & iBit) {
                APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(k);
                TVector4 vDelta = pPlayer->m_vTranslation - aoCandidates[e].m_vPos;
                TFLOAT fDistanceSq = vDelta.MagnitudeSq();
                TFLOAT fRadius = g_pUnk80195B1C->m_pUnk8->m_fUnk30;
                if (!(fDistanceSq > fRadius * fRadius)) {
                    iPlayers &= ~(1 << k);
                    TUnk7F1E30B4 *pBeam = &m_aoBeams[m_iCount];
                    pBeam->m_iUnkA0 = aoCandidates[e].m_iIndex;
                    pBeam = &m_aoBeams[m_iCount];
                    pBeam->m_pUnkA4 = pPlayer;
                    pBeam = &m_aoBeams[m_iCount];
                    pBeam->m_oBeam.Unk7F1DEE74(aoCandidates[e].m_vPos, Unk7F1E3000(m_iCount));
                    m_iCount++;
                    pPlayer->Unk7F084650(m_pUnk2E0 ? m_pUnk2E0 + 0x18 : TNULL, 0x65, TNULL);
                    iAdded++;
                    bStarted = TTRUE;
                    if (iAdded >= a_iMax)
                        break;
                }
            }
        }
    }
    return bStarted;
}

void TUnk7F1E28BC::Unk7F1E2F08()
{
    m_iCount = 0;
}

TVector4 TUnk7F1E28BC::Unk7F1E2F14(TINT a_iBeam)
{
    TUnk7F1E30B4 *pBeam = &m_aoBeams[a_iBeam];
    if (pBeam->m_iUnkA0 == -1)
        return m_vTarget;
    TUnk7F1E30B4 *pFrom = &m_aoBeams[pBeam->m_iUnkA0];
    ANTWorldEntity *pEntity = pFrom->m_pUnkA4;
    TVector4 vPosition = pEntity->m_vTranslation;
    vPosition.y -= pEntity->Unk7F084640()->y * 0.5f;
    TUnk7F1E30B4 *pTo = &m_aoBeams[pBeam->m_iUnkA0];
    return pTo->m_pUnkA4->m_vTranslation;
}

TVector4 TUnk7F1E28BC::Unk7F1E3000(TINT a_iBeam)
{
    TUnk7F1E30B4 *pBeam = &m_aoBeams[a_iBeam];
    ANTWorldEntity *pEntity = pBeam->m_pUnkA4;
    TVector4 vPosition = pEntity->m_vTranslation;
    vPosition.y -= pEntity->Unk7F084640()->y * 0.5f;
    return vPosition;
}

TUnk7F1E30B4::TUnk7F1E30B4()
{
    TString8 oName1("fx_shrinkray", 0);
    TString8 oName2("fx_shrinkrayadd", 0);
    m_oBeam.Unk7F1DEA7C(oName1, oName2, lbl_8019711C, 1.0f, 2.5f, 0.5f);
}
