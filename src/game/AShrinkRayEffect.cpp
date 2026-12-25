// Unit 0x7F1E28BC-0x7F1E3154: AShrinkRayEffect (include/game/AShrinkRayEffect.h), the
// shrink ray's effect: beams from the ray's target to nearby characters.
#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TMemory.h"
#include "game/AShrinkRayEffect.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/ABossData.h"
#include "game/APlayerManager.h"

extern TPString8 g_strLaserFlash;

AShrinkRayEffect::AShrinkRayEffect()
{
    m_iState = 0;
}

AShrinkRayEffect::~AShrinkRayEffect()
{
}

void AShrinkRayEffect::Start(const TVector4 &a_rTarget)
{
    if (m_iState != 1) {
        m_iCount = 0;
        m_fSearchTime = 0.0f;
        m_fTimeLeft = ABossData::ms_pSingleton->m_pTuning->m_fShrinkRayStart;
        m_vTarget = a_rTarget;
        m_iState = 1;
    }
}

void AShrinkRayEffect::Update(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 0:
        break;
    case 1:
        UpdateSpread(a_fDeltaTime);
        m_fTimeLeft -= a_fDeltaTime;
        if (m_fTimeLeft < 0.0f)
            m_fTimeLeft = 0.0f;
        if (m_fTimeLeft <= 0.0f && m_fSearchTime <= 0.0f) {
            ClearBeams();
            m_iState = 0;
        }
        break;
    }
    for (TINT i = 0; i < 4; i++) {
        ALineEffect &rBeam = m_aoBeams[i].m_oBeam;
        TBOOL bActive = rBeam.m_iPhase != 0;
        if (bActive == TTRUE) {
            rBeam.m_vEnd = GetBeamStart(i);
            rBeam.Update(GetBeamEnd(i), a_fDeltaTime);
        }
    }
}

void AShrinkRayEffect::UpdateSpread(TFLOAT a_fDeltaTime)
{
    m_fSearchTime -= a_fDeltaTime;
    if (m_fSearchTime <= 0.0f) {
        m_fSearchTime = 0.0f;
        if (SpreadBeams(m_iCount == 0 ? 1 : 2) == TTRUE) {
            m_fSearchTime = ABossData::ms_pSingleton->m_pTuning->m_fShrinkRaySearchTime;
            m_fTimeLeft = ABossData::ms_pSingleton->m_pTuning->m_fShrinkRayStart;
        }
    }
}

TBOOL AShrinkRayEffect::SpreadBeams(TINT a_iMax)
{
    AShrinkRayCandidate aoCandidates[4];
    TINT iFound = 0;
    if (m_iCount == 0) {
        aoCandidates[0].m_iIndex = -1;
        aoCandidates[0].m_vPos = m_vTarget;
        iFound = 1;
    } else {
        TINT iFree = (1 << m_iCount) - 1;
        for (TINT i = 0; i < m_iCount; i++) {
            if (m_aoBeams[i].m_iParentBeam >= 0)
                iFree &= ~(1 << m_aoBeams[i].m_iParentBeam);
        }
        if (iFree == 0)
            return TFALSE;
        iFound = 0;
        for (TINT i = 0; i < m_iCount; i++) {
            TINT iBit = 1 << i;
            if (iFree & iBit) {
                aoCandidates[iFound].m_iIndex = i;
                aoCandidates[iFound].m_vPos = GetBeamStart(i);
                iFound++;
            }
        }
    }

    TINT iPlayers = 0xF;
    for (TINT k = 0; k <= 3; k++) {
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(k);
        TBOOL bUsed = TFALSE;
        for (TINT j = 0; j < m_iCount; j++) {
            if (m_aoBeams[j].m_pHitCharacter == pPlayer)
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
                APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(k);
                TVector4 vDelta = pPlayer->m_vTranslation - aoCandidates[e].m_vPos;
                TFLOAT fDistanceSq = vDelta.MagnitudeSq();
                TFLOAT fRadius = ABossData::ms_pSingleton->m_pAttackRanges->m_fShrinkRayRadius;
                if (fDistanceSq <= fRadius * fRadius) {
                    iPlayers &= ~(1 << k);
                    AShrinkRayBeam *pBeam = &m_aoBeams[m_iCount];
                    pBeam->m_iParentBeam = aoCandidates[e].m_iIndex;
                    pBeam = &m_aoBeams[m_iCount];
                    pBeam->m_pHitCharacter = pPlayer;
                    pBeam = &m_aoBeams[m_iCount];
                    pBeam->m_oBeam.Fire(aoCandidates[e].m_vPos, GetBeamStart(m_iCount));
                    m_iCount++;
                    pPlayer->HandleMessage(m_pWeapon ? m_pWeapon + 0x18 : TNULL, 0x65, TNULL);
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

void AShrinkRayEffect::ClearBeams()
{
    m_iCount = 0;
}

TVector4 AShrinkRayEffect::GetBeamEnd(TINT a_iBeam)
{
    AShrinkRayBeam *pBeam = &m_aoBeams[a_iBeam];
    if (pBeam->m_iParentBeam == -1)
        return m_vTarget;
    AShrinkRayBeam *pFrom = &m_aoBeams[pBeam->m_iParentBeam];
    ANTWorldEntity *pEntity = pFrom->m_pHitCharacter;
    TVector4 vPosition = pEntity->m_vTranslation;
    vPosition.y -= pEntity->GetHalfSize()->y * 0.5f;
    AShrinkRayBeam *pTo = &m_aoBeams[pBeam->m_iParentBeam];
    return pTo->m_pHitCharacter->m_vTranslation;
}

TVector4 AShrinkRayEffect::GetBeamStart(TINT a_iBeam)
{
    AShrinkRayBeam *pBeam = &m_aoBeams[a_iBeam];
    ANTWorldEntity *pEntity = pBeam->m_pHitCharacter;
    TVector4 vPosition = pEntity->m_vTranslation;
    vPosition.y -= pEntity->GetHalfSize()->y * 0.5f;
    return vPosition;
}

AShrinkRayBeam::AShrinkRayBeam()
{
    TString8 oName1("fx_shrinkray", 0);
    TString8 oName2("fx_shrinkrayadd", 0);
    m_oBeam.Create(oName1, oName2, g_strLaserFlash, 1.0f, 2.5f, 0.5f);
}

// Stand-in for the constant of a function stripped from the retail build
// (the -1.0f between the beam constructor's constants and the vtable).
static TSTRIPPED TFLOAT AShrinkRayEffect_StrippedMinusOne() { return -1.0f; }
