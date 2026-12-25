// Unit 0x7F09A928-0x7F09B16C (was game/APatrick.cpp): APatrick
// (include/game/APatrick.h).
#include <new>
#include "game/APatrick.h"
#include "game/AFlyThroughState.h"
#include "game/APropInteractable.h"
#include "game/APlayerBehaviour.h"
#include "game/AVoiceData.h"
#include "game/ARandom.h"
#include "game/AApplication.h"
#include "game/AMotorComponent.h"
#include "game/AHudElementManager.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "game/AGameStateController.h"

TDEFINE_CLASS(APatrick, ASandy, 0x10000, 16);

APatrick::APatrick()
    : ASandy("patrick")
{
    m_iIntroLinePending = 0;
    m_fAnimationTime = -1.0f;
    m_fChatterDelay = -1.0f;

    SetVisible(0);
    m_fMoveSpeed = 3.0f;
    m_fSpeed = 2.5f;
    m_oEntityFlags.Set(2, TFALSE);
    APlayerBehaviour *pBehaviour = m_oComponents.m_pBehaviour;
    pBehaviour->m_iUnkF0 = 1;
    pBehaviour->m_iUnkF4 = 0;
    SetFacingDirection(m_oComponents.m_pMotor->GetFacing());
    CreateHelper();
    SetIdleCue(0x289);
    SetIdleSound(AVoiceData::ms_pSingleton->m_pPatrick->m_iIdleChance,
                AVoiceData::ms_pSingleton->m_pPatrick->m_fMinIdleDelay,
                AVoiceData::ms_pSingleton->m_pPatrick->m_fMaxIdleDelay);

    if (m_pHudElement) {
        AHudElementManager::ms_pSingleton->RemoveMessageBox(m_pHudElement);
        delete m_pHudElement;
        m_pHudElement = TNULL;
    }

    m_strActorName = "patrick";
}

void APatrick::OnTriggered(ANTWorldEntity *a_pEntity, void *a_pUnk2)
{
    TClass *pClass = &APropInteractable::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pClass))
        m_fAnimationTime = 0.0f;
    ASandy::OnTriggered(a_pEntity, a_pUnk2);
}

void APatrick::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fAnimationTime > 2.13f) {
        SetVisible(1);
    } else if (m_fAnimationTime >= 0.0f) {
        m_fAnimationTime += a_fDeltaTime;
    }

    if (IsVisible()) {
        ASandy::Tick(a_fDeltaTime);
        if (m_pLocationIcon && m_oComponents.m_pBehaviour->GetPathNode() == TNULL)
            m_pLocationIcon->m_iEnabled = 0;

        if (IsPlayingFlyThrough() && GetState() == 1) {
            if (m_fChatterDelay < 0.0f) {
                SayMaybe(0x289, 1);
                m_fChatterDelay = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(5.0f, 8.0f);
            } else {
                m_fChatterDelay -= a_fDeltaTime;
            }
        }
    }
}

TBOOL APatrick::IsPlayingFlyThrough()
{
    ANTWorldEntity *pState = m_oComponents.m_pBehaviour->GetPathNode();
    if (!pState)
        return TFALSE;

    const TCHAR *sz;
    {
        TPString8 str;
        str = pState->m_strEntityName;
        const TString8 *pStr = str;
        sz = pStr->m_pBuffer;
    }

    if (!TStringManager::String8CompareNoCase(sz, "patpoint04")
        || !TStringManager::String8CompareNoCase(sz, "patpoint06")
        || !TStringManager::String8CompareNoCase(sz, "patpoint13")
        || !TStringManager::String8CompareNoCase(sz, "patpoint14")
        || !TStringManager::String8CompareNoCase(sz, "patpoint15")
        || !TStringManager::String8CompareNoCase(sz, "patpoint16")) {
        AGameState *pObject = AGameStateController::ms_pSingleton->GetCurrentState();
        TClass *pClass = &AFlyThroughState::ms_oClass;
        return pObject->IsA(pClass);
    }
    return TFALSE;
}

void APatrick::SayFollowMe()
{
    TINT b = 0;
    TVector4 vUnk = m_oComponents.m_pBehaviour->GetPathNodePosition();
    if (vUnk.IsEqual(TVector4::VEC_ZERO) != 1)
        b = m_iIntroLinePending == 1;
    if (b != 0) {
        AGameState *pObject = AGameStateController::ms_pSingleton->GetCurrentState();
        TClass *pClass = &AFlyThroughState::ms_oClass;
        if (pObject->IsA(pClass)) {
            SayMaybe(0x28A, 1);
            m_iIntroLinePending = 0;
        } else {
            SayMaybe(0x28A, AVoiceData::ms_pSingleton->m_pPatrick->m_iSayChance2);
        }
    } else {
        m_iIntroLinePending = 1;
    }
}

// Inline: the original emits these after the static initialiser.
inline TBOOL APatrick::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    return ANTCharEntity::SetInSequence(a_iStart, a_pSeq, a_iActor);
}

inline TBOOL APatrick::IsPathOffNetwork()
{
    return TTRUE;
}

inline void APatrick::OnIntroOver()
{
}

inline const TCHAR *APatrick::GetFaceName()
{
    return "PatrickFace";
}
