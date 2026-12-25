// Unit 0x7F200B7C-0x7F2017A8 (was game/ASBL1BoulderChaseState.cpp):
// ASBL1BoulderChaseState (include/game/ASBL1BoulderChaseState.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ASBL1BoulderChaseState.h"
#include "game/APlayerEntity.h"
#include "game/APlayerManager.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/APlayerBehaviour.h"

extern T2GlobalAllocator g_oGlobalAllocator __asm__("g_oGlobalAllocator");

TDEFINE_CLASS(ASBL1BoulderChaseState, AMiniGameState, 0, 4);

// The vector's Clear destroys the curve through its virtual destructor
// (defined at the end of the file, where the original has it).
template <>
void T2DynamicVector<ACurveElement>::Clear();

ASBL1BoulderChaseState::ASBL1BoulderChaseState()
    : m_vecCameras(&g_oGlobalAllocator, 0x20, 0x20), m_vecTargets(&g_oGlobalAllocator, 0x20, 0x20),
      m_iCamera(0), m_fCurvePosition(0.0f), m_fCameraTime(0.0f)
{
}

ASBL1BoulderChaseState::~ASBL1BoulderChaseState()
{
}

void ASBL1BoulderChaseState::CreateCurves(const TCHAR *a_szName, T2DynamicVector<ACurveElement> *a_pCurves)
{
    TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), a_szName);
    AWaypointEntity *pEntity = (AWaypointEntity *)ANTWorldEntity::FindEntity(oName);

    if (pEntity == TNULL)
        return;

    AWaypointEntity *pNode = (AWaypointEntity *)pEntity->m_pNextInPath;
    if (pNode == TNULL)
        return;

    TVector4 v10, v20, v30, v40;
    const TFLOAT fScale = 25.0f;
    v10 = pEntity->m_vTranslation;
    v30 = pEntity->m_vTranslation - pNode->m_vTranslation;
    v30.Normalise();
    v30.x = -v30.x;
    v30.y = -v30.y;
    v30.z = -v30.z;
    v30.Multiply(fScale);

    while (pNode != TNULL) {
        v20 = pNode->m_vTranslation;

        if (pNode->m_pNextInPath != TNULL) {
            v40 = ((AWaypointEntity *)pNode->m_pNextInPath)->m_vTranslation - pNode->m_vTranslation;
            v40.Normalise();
            v40.Multiply(fScale);
        } else {
            v40 = v30;
            v40.x = -v40.x;
            v40.y = -v40.y;
            v40.z = -v40.z;
        }

        a_pCurves->PushBack()->m_oCurve.Set(v10, v30, v20, v40);
        v10 = v20;
        pNode = (AWaypointEntity *)pNode->m_pNextInPath;
        v30 = v40;
    }
}

void ASBL1BoulderChaseState::OnInsertion()
{
    CreateCurves("BoulderCam0", &m_vecCameras);
    CreateCurves("BoulderCamTarget0", &m_vecTargets);
    ACameraController::ms_pSingleton->SetMode(5);

    // Each player's start and end entities are "Bstart<N>" and "Bend<N>".
    static const TCHAR *s_szStartPrefix = "Bstart";
    static const TCHAR *s_szTargetPrefix = "Bend";

    APlayerManager *pSingleton = APlayerManager::ms_pSingleton;
    TString8 strStart, strTarget;

    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = pSingleton->m_apPlayers[i];
        if (pPlayer == TNULL)
            continue;

        strStart.Format("%s%d", s_szStartPrefix, i + 1);
        strTarget.Format("%s%d", s_szTargetPrefix, i + 1);

        ANTWorldEntity *pStart = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), strStart.m_pBuffer));
        ANTWorldEntity *pTarget = ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), strTarget.m_pBuffer));

        if (pStart != TNULL && pTarget != TNULL) {
            if (!pPlayer->IsPlayerControlled()) {
                pPlayer->m_oComponents.m_pBehaviour->StartScriptedMove(pStart->m_vTranslation, pTarget->m_vTranslation);
            } else {
                pPlayer->SetPosition(pStart->m_vTranslation);
                pPlayer->ResetPlayerState();
            }
        }
    }
}

void ASBL1BoulderChaseState::OnRemoval()
{
    TBOOL bUnk = ACameraController::ms_pSingleton != TNULL;
    if (bUnk)
        ACameraController::ms_pSingleton->SetMode(2);

    APlayerEntity **ppPlayer = APlayerManager::ms_pSingleton->m_apPlayers.GetArray();
    for (TUINT iCount = 4; iCount != 0; iCount--) {
        APlayerEntity *pPlayer = *ppPlayer++;
        if (pPlayer != TNULL)
            pPlayer->m_oComponents.m_pBehaviour->EndScriptedMove();
    }
}

TBOOL ASBL1BoulderChaseState::UpdateGame(TFLOAT a_fDeltaTime)
{
    if (!UpdateCameraCurve(a_fDeltaTime)) {
        m_pOwnerState->RemoveChildState(this);
        return TFALSE;
    }
    return AMiniGameState::OnUpdate(a_fDeltaTime);
}

TBOOL ASBL1BoulderChaseState::UpdateCameraCurve(TFLOAT a_fDeltaTime)
{
    static TFLOAT s_fUnkLimit = 2.5f;
    static TFLOAT s_fUnkSpeed = 0.005f;
    TFLOAT fLimit = s_fUnkLimit * a_fDeltaTime;
    TFLOAT fDistance = 0.0f;
    ACurve *pCurve = &m_vecCameras[m_iCamera].m_oCurve;
    TVector4 vStart;
    TVector4 vEnd;
    TVector4 vInitial = pCurve->GetPoint(m_fCurvePosition);

    do {
        vStart = pCurve->GetPoint(m_fCurvePosition);
        TFLOAT fNext = m_fCurvePosition + a_fDeltaTime * s_fUnkSpeed;
        m_fCurvePosition = fNext;

        if (fNext <= 1.0f) {
        } else {
            m_fCurvePosition = 0.0f;
            if (++m_iCamera >= m_vecCameras.Size() - 1)
                return TFALSE;
            pCurve = &m_vecCameras[m_iCamera].m_oCurve;
        }

        vEnd = pCurve->GetPoint(m_fCurvePosition);
        fDistance += TVector4::Distance(vStart, vEnd);
    } while (fDistance < fLimit);

    TVector4 vFinal = m_vecTargets[m_iCamera].m_oCurve.GetPoint(m_fCurvePosition);
    ((ACameraView *)ACameraManager::ms_pSingleton->GetCurrentCamera())->LookAtPoint(vEnd, vFinal);

    m_fCameraTime -= a_fDeltaTime;
    if (m_fCameraTime > 0.0f) {
    } else {
        ACameraController::ms_pSingleton->AddShake(0, 0.01f, 0.1f);
        m_fCameraTime = 0.1f;
    }
    return TTRUE;
}

// The vector's Clear destroys the curve through its virtual destructor.
template <>
void T2DynamicVector<ACurveElement>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((ACurveElement *)m_poElements + i)->m_oCurve.~ACurve();
    m_iNumElements = 0;
}
