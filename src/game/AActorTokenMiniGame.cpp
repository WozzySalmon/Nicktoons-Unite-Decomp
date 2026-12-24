// Unit 0x7F1A1360-0x7F1A22EC (was game/Unk7F1A1360.cpp): AActorTokenMiniGame
// (include/game/AActorTokenMiniGame.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x800913D4), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Static.h"
#include "game/AActorTokenMiniGame.h"
#include "game/AAnimatableObject.h"
#include "game/APlayerEntity.h"
#include "game/ATriggerCounter.h"
#include "game/AEntityParams.h"
#include "game/TUnk7F1C9FA4.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195958.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195F00.h"
#include "game/TUnk80195F28.h"
#include "toshi/T2Locale.h"
#include "game/AApplication.h"

// The two pooled animation names are this unit's own TPString8Statics at
// 0x8012C354 and 0x8012C360.
static TPString8Static s_strIdleActorToken = "idle_lp";
static TPString8Static s_strTalkActorToken = "talk";

TDEFINE_CLASS(AActorTokenMiniGame, AWorldPropAnimated, 0x10000, 16);

AActorTokenMiniGame::AActorTokenMiniGame()
    : AWorldPropAnimated()
{
    ResetTalk();
}

AActorTokenMiniGame::AActorTokenMiniGame(const TPString8 &a_rName)
    : AWorldPropAnimated(a_rName)
{
    ResetTalk();
}

void AActorTokenMiniGame::ResetTalk()
{
    m_fUnk288 = -1.0f;
    m_iUnk284 = 0;
    m_fUnk28C = 0.0f;
    m_fUnk290 = 0.0f;
    m_pUnk4A4 = TNULL;
    ClearTalkingPlayer();
    SetVisible(1);
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 0.85f);
}
AActorTokenMiniGame::~AActorTokenMiniGame()
{
}

void AActorTokenMiniGame::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    TUnk7F0699C0 *pTargets = a_pProperties->Unk7F0699C0("StartTargets");
    if (pTargets && pTargets->m_iUnk08 == 7) {
        const char **ppNames = pTargets->m_pUnk10;
        for (TINT i = 0; i < pTargets->m_iUnk0C && i + 1 <= 0x20; i++)
            m_aStr294[i] = ppNames[i];
    }

    a_pProperties->Unk7F069C10(m_fUnk28C, "StartTargetTimeDelay");
    a_pProperties->Unk7F069C10(m_fUnk290, "CompletionTargetTimeDelay");

    const char *szName;
    a_pProperties->Unk7F069ED8(szName, "BumpLinesStart");
    m_iUnk270 = TUnk80195F28::ms_pSingleton->Unk7F245634(szName);
    a_pProperties->Unk7F069ED8(szName, "BumpLinesIncomplete");
    m_iUnk274 = TUnk80195F28::ms_pSingleton->Unk7F245634(szName);
    a_pProperties->Unk7F069ED8(szName, "BumpLinesUponCompletion");
    m_iUnk278 = TUnk80195F28::ms_pSingleton->Unk7F245634(szName);
    a_pProperties->Unk7F069ED8(szName, "BumpLinesJustCompleted");
    m_iUnk27C = TUnk80195F28::ms_pSingleton->Unk7F245634(szName);
    a_pProperties->Unk7F069ED8(szName, "BumpLinesMoveOn");
    m_iUnk280 = TUnk80195F28::ms_pSingleton->Unk7F245634(szName);
}

void AActorTokenMiniGame::PostCreate()
{
    ANTWorldEntity **ppEntity = m_apUnk420;
    TString8 *pStr = m_aStr294.GetArray();
    for (TINT i = 0; i < 0x21; i++) {
        if (*pStr && pStr->Length()) {
            ANTEntityManager *pSingleton = ANTEntityManager::ms_pSingleton;
            TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), *pStr, TNULL);
            *ppEntity = pSingleton->FindEntity(oName);
        } else {
            *ppEntity = TNULL;
        }
        ppEntity++;
        pStr++;
    }
    AWorldPropAnimated::PostCreate();
}

void AActorTokenMiniGame::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (TUnk80195F00::ms_pSingleton->IsPlaying() == 1) {
        if (m_iUnk30 != 3)
            PlayIdleAnimation();
    } else {
        if (HasTalkFinished(a_fDeltaTime))
            PlayIdleAnimation();

        if (m_fUnk288 >= 0.0f) {
            m_fUnk288 -= a_fDeltaTime;
            if (m_fUnk288 < 0.0f) {
                if (m_iUnk284 == 0)
                    TriggerStartTargets();
                else if (m_iUnk284 == 3)
                    TriggerCompleteTargets();
            }
        }

        if (m_pUnk4A8 && m_iUnk4B0 == 1) {
            m_fUnk4AC -= a_fDeltaTime;
            if (TVector4::DistanceSq(m_vTranslation, m_pUnk4A8->m_vTranslation) > 25.0f) {
                TUnk80195958::ms_pSingleton->HideMessage();
                ClearTalkingPlayer();
            } else if (m_fUnk4AC <= 0.0f) {
                ClearTalkingPlayer();
            }
        }
    }
}

void AActorTokenMiniGame::PlayTalkAnimation()
{
    m_pAnimD0->PlayAnimation(s_strTalkActorToken.m_oString);
}

TBOOL AActorTokenMiniGame::HasTalkFinished(TFLOAT a_fUnk)
{
    if (m_pAnimD0->IsPlayingAnimation(s_strTalkActorToken.m_oString)) {
        TFLOAT fDuration = m_pAnimD0->GetAnimationTime(s_strTalkActorToken.m_oString);
        TFLOAT fCurrent = m_pAnimD0->GetAnimationDuration(s_strTalkActorToken.m_oString);
        return fDuration + a_fUnk >= fCurrent;
    }
    return 1;
}

void AActorTokenMiniGame::PlayIdleAnimation()
{
    if (!m_pAnimD0->IsPlayingAnimation(s_strIdleActorToken.m_oString))
        m_pAnimD0->PlayAnimation(s_strIdleActorToken.m_oString);
}

void AActorTokenMiniGame::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (a_iUnk != 0x8D)
        return;

    SetTalkingPlayer((TObject *)a_pUnk);
    switch (m_iUnk284) {
    case 0:
        OnTalkIntro(a_pUnk, a_iUnk, a_pOut);
        break;
    case 1:
        OnTalkInProgress(a_pUnk, a_iUnk, a_pOut);
        break;
    case 2:
        OnTalkComplete(a_pUnk, a_iUnk, a_pOut);
        break;
    case 3:
        OnTalkFinished(a_pUnk, a_iUnk, a_pOut);
        break;
    case 4:
        OnTalkAfterwards(a_pUnk, a_iUnk, a_pOut);
        break;
    }

}

void AActorTokenMiniGame::OnTalkIntro(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ShowDialog(m_iUnk270, 1);
    m_fUnk288 = m_fUnk28C;
}

void AActorTokenMiniGame::OnTalkInProgress(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ShowDialog(m_iUnk274, 1);
}

void AActorTokenMiniGame::OnTalkComplete(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ShowDialog(m_iUnk278, 0);
    m_iUnk284 = 3;
}

void AActorTokenMiniGame::OnTalkFinished(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ShowDialog(m_iUnk27C, 1);
    m_fUnk288 = m_fUnk290;
    if (m_pUnk4A4)
        m_pUnk4A4->ShowCounterHud(0);
}

void AActorTokenMiniGame::OnTalkAfterwards(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ShowDialog(m_iUnk280, 1);
}

void AActorTokenMiniGame::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (a_pUnk2) {
        TUnk7F1A1D24Arg *pArg = static_cast<TUnk7F1A1D24Arg *>(a_pUnk2);
        if (pArg->m_iUnk0 == 2) {
            SetPosition(pArg->m_pUnk4->m_vTranslation);
            ResetComponents();
        }
    } else if (m_iUnk284 == 0) {
        Unk7F1A2284(a_pUnk, a_pUnk2);
        TriggerStartTargets();
        SetTalkingPlayer(TNULL);
        OnTalkIntro(TNULL, -1, TNULL);
    } else if (m_iUnk284 == 1) {
        Unk7F1A2288(a_pUnk, a_pUnk2);
        SetTalkingPlayer(TNULL);
        OnTalkComplete(TNULL, -1, TNULL);
    }
}

void AActorTokenMiniGame::TriggerStartTargets()
{
    for (TINT i = 0; i < 0x21; i++) {
        if (!m_apUnk420[i])
            break;
        if (!m_pUnk4A4 && m_apUnk420[i]->GetClass()->IsA(&ATriggerCounter::ms_oClass))
            m_pUnk4A4 = static_cast<ATriggerCounter *>(m_apUnk420[i]);
        m_apUnk420[i]->OnTriggered(this, TNULL);
    }
    m_iUnk284 = 1;
}

void AActorTokenMiniGame::TriggerCompleteTargets()
{
    TriggerAllTargets(this);
    m_iUnk284 = 4;
}

TVector4 AActorTokenMiniGame::GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    if (a_rcVec.y > 0.0f) {
        ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(a_pMotor->m_pUnk0C);
        TVector4 oVec = pEntity->GetTranslation() - GetTranslation();
        oVec.NormaliseXZ();
        return oVec;
    }
    return TVector4::VEC_ZERO;
}

void AActorTokenMiniGame::ShowDialog(TINT a_iString, TINT a_iUnk)
{
    if (a_iString < 0)
        return;

    m_iUnk4B0 = 0;
    TUnk7F1C9FA4 *pState = new TUnk7F1C9FA4(8);
    AGameStateController::ms_pSingleton->Unk7F011918(pState);
    TUnk7F1CE928 *pUnk5C = pState->m_pUnk5C;
    TWCHAR *pText = T2Locale::ms_pSingleton->GetString(a_iString);
    TINT iUnk = a_iUnk == 1 ? Unk7F1A228C() : 0;
    pUnk5C->ShowCharacterMessage(pText, iUnk);
}

void AActorTokenMiniGame::SetTalkingPlayer(TObject *a_pObject)
{
    if (a_pObject) {
        TClass *pClass = &APlayerEntity::ms_oClass;
        if (a_pObject->GetClass()->IsA(pClass)) {
            TFLOAT fTime = TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk58;
            m_pUnk4A8 = static_cast<ANTWorldEntity *>(a_pObject);
            m_fUnk4AC = fTime;
            return;
        }
    }
    ClearTalkingPlayer();
}

void AActorTokenMiniGame::ClearTalkingPlayer()
{
    m_pUnk4A8 = TNULL;
    m_fUnk4AC = 0.0f;
    m_iUnk4B0 = -1;
}
