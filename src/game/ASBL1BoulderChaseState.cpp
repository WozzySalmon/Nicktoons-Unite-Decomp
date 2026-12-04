// Unit 0x7F200B7C-0x7F2017A8 (was game/Unk7F200B7C.cpp):
// ASBL1BoulderChaseState (include/game/ASBL1BoulderChaseState.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ASBL1BoulderChaseState.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D14.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/APlayerBehaviour.h"

extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");
extern const TCHAR *lbl_80195DC8 __asm__("lbl_80195DC8");
extern const TCHAR *lbl_80195DCC __asm__("lbl_80195DCC");
extern TFLOAT lbl_80195DD0 __asm__("lbl_80195DD0");
extern TFLOAT lbl_80195DD4 __asm__("lbl_80195DD4");

TDEFINE_CLASS(ASBL1BoulderChaseState, AMiniGameState, 0, 4);

// The vector's Clear destroys the curve through its virtual destructor.
template <>
void T2DynamicVector<TUnk7F2015DC>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((TUnk7F2015DC *)m_poElements + i)->m_oCurve.~TUnk7F28ED54();
    m_iNumElements = 0;
}

ASBL1BoulderChaseState::ASBL1BoulderChaseState()
    : m_vecCameras(&lbl_80197624, 0x20, 0x20), m_vecTargets(&lbl_80197624, 0x20, 0x20),
      m_iUnk8C(0), m_fUnk90(0.0f), m_fUnk94(0.0f)
{
}

ASBL1BoulderChaseState::~ASBL1BoulderChaseState()
{
}

void ASBL1BoulderChaseState::Unk7F200D44(const TCHAR *a_szName, T2DynamicVector<TUnk7F2015DC> *a_pCurves)
{
    TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_szName);
    AWaypointEntity *pEntity = (AWaypointEntity *)ANTWorldEntity::Unk7F0835F0(oName);

    if (pEntity == TNULL)
        return;

    AWaypointEntity *pNode = (AWaypointEntity *)pEntity->m_pUnkD0;
    if (pNode == TNULL)
        return;

    TVector4 v10, v20, v30, v40;
    v10 = pEntity->m_vTranslation;
    v30 = pEntity->m_vTranslation - pNode->m_vTranslation;
    v30.Normalise();
    v30.x = -v30.x;
    v30.y = -v30.y;
    v30.z = -v30.z;
    v30.Multiply(25.0f);

    while (pNode != TNULL) {
        v20 = pNode->m_vTranslation;

        if (pNode->m_pUnkD0 != TNULL) {
            v40 = ((AWaypointEntity *)pNode->m_pUnkD0)->m_vTranslation - pNode->m_vTranslation;
            v40.Normalise();
            v40.Multiply(25.0f);
        } else {
            v40 = v30;
            v40.x = -v40.x;
            v40.y = -v40.y;
            v40.z = -v40.z;
        }

        a_pCurves->PushBack()->Set(v10, v30, v20, v40);
        v10 = v20;
        v30 = v40;
        pNode = (AWaypointEntity *)pNode->m_pUnkD0;
    }
}

void ASBL1BoulderChaseState::OnInsertion()
{
    Unk7F200D44("BoulderCam0", &m_vecCameras);
    Unk7F200D44("BoulderCamTarget0", &m_vecTargets);
    TUnk80195960::ms_pSingleton->Unk7F070FF4(5);

    APlayerEntity **ppPlayer = TUnk80195D14::ms_pSingleton->m_apPlayers.GetArray();
    TString8 strStart, strTarget;

    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = ppPlayer[i];
        if (pPlayer == TNULL)
            continue;

        strStart.Format("%s%d", lbl_80195DC8, i + 1);
        strTarget.Format("%s%d", lbl_80195DCC, i + 1);

        ANTWorldEntity *pStart = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), strStart.m_pBuffer));
        ANTWorldEntity *pTarget = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), strTarget.m_pBuffer));

        if (pStart != TNULL && pTarget != TNULL) {
            if (!pPlayer->Unk7F080388()) {
                pPlayer->m_oComponents.m_pBehaviour->Unk7F0B1B84(pStart->m_vTranslation, pTarget->m_vTranslation);
            } else {
                pPlayer->Unk7F084118(pStart->m_vTranslation);
                pPlayer->Unk7F0A33DC();
            }
        }
    }
}

void ASBL1BoulderChaseState::OnRemoval()
{
    TBOOL bUnk = TUnk80195960::ms_pSingleton != TNULL;
    if (bUnk)
        TUnk80195960::ms_pSingleton->Unk7F070FF4(2);

    APlayerEntity **ppPlayer = TUnk80195D14::ms_pSingleton->m_apPlayers.GetArray();
    for (TUINT iCount = 4; iCount != 0; iCount--) {
        APlayerEntity *pPlayer = *ppPlayer++;
        if (pPlayer != TNULL)
            pPlayer->m_oComponents.m_pBehaviour->Unk7F0B1C28();
    }
}

TBOOL ASBL1BoulderChaseState::Unk27(TFLOAT a_fDeltaTime)
{
    if (!Unk7F201378(a_fDeltaTime)) {
        m_pOwnerState->RemoveChildState(this);
        return TFALSE;
    }
    return AMiniGameState::OnUpdate(a_fDeltaTime);
}

TBOOL ASBL1BoulderChaseState::Unk7F201378(TFLOAT a_fDeltaTime)
{
    TFLOAT fLimit = lbl_80195DD0 * a_fDeltaTime;
    TFLOAT fZero = 0.0f;
    TFLOAT fOne = 1.0f;
    TFLOAT fDistance = 0.0f;
    TUnk7F28ED54 *pCurve = &m_vecCameras[m_iUnk8C].m_oCurve;
    TVector4 vInitial = pCurve->GetPoint(m_fUnk90);
    TVector4 vEnd;

    while (TTRUE) {
        TVector4 vStart = pCurve->GetPoint(m_fUnk90);
        TFLOAT fNext = m_fUnk90 + a_fDeltaTime * lbl_80195DD4;
        m_fUnk90 = fNext;

        if (fNext <= fOne) {
        } else {
            m_fUnk90 = fZero;
            m_iUnk8C++;
            if (m_iUnk8C >= m_vecCameras.Size() - 1)
                return TFALSE;
            pCurve = &m_vecCameras[m_iUnk8C].m_oCurve;
        }

        vEnd = pCurve->GetPoint(m_fUnk90);
        fDistance += TVector4::Distance(vStart, vEnd);
        if (fDistance >= fLimit)
            break;
    }

    TVector4 vFinal = pCurve->GetPoint(m_fUnk90);
    ((TUnk7F01F518 *)TUnk80195670::ms_pSingleton->GetUnk4())->Unk7F01F518(vEnd, vFinal);

    m_fUnk94 -= a_fDeltaTime;
    if (m_fUnk94 > 0.0f) {
    } else {
        TUnk80195960::ms_pSingleton->Unk7F071F60(0, 0.01f, 0.1f);
        m_fUnk94 = 0.1f;
    }
    return TTRUE;
}
