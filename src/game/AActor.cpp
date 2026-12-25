// Unit 0x7F19D478-0x7F19DE10: AActor, the base of the animated actors that
// plays a sound, listens to an animatable object's model and handles the
// c_r_hand animation breakpoint (include/game/AActor.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/AActor.h"
#include "game/ASoundManager.h"
#include "game/AProjectileVlad.h"
#include "game/ATimmyWeapon.h"
#include "game/ABossData.h"
#include "game/AProjectileManager.h"
#include "toshi/TStringManager.h"
#include "game/AToshiAnimationInterface.h"

// The string table and the singleton objects are owned by other units.
extern TPString8 g_strShoot;

TDEFINE_CLASS(AActor, ANTWorldEntityAnimated, 0x10000, 16);

AActor::AActor() : m_iSound(-1)
{
}

AActor::~AActor()
{
}

TBOOL AActor::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    if (TStringManager::String8CompareNoCase(m_strActorName.m_pBuffer, "harvester_SS") == 0 ||
        TStringManager::String8CompareNoCase(m_strActorName.m_pBuffer, "harvester_SS_02") == 0) {
        if (a_iStart == 1)
            SetSoundPlaying(1, 0x104);
        else
            SetSoundPlaying(0, -1);
    }
    return ANTWorldEntityAnimated::SetInSequence(a_iStart, a_pSeq, a_iActor);
}

TBOOL AActor::ConnectToModel(const TString8 &a_rString, TINT a_iId)
{
    TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), a_rString);
    AAnimatableObjectManager *pManager = AAnimatableObjectManager::ms_pSingleton;
    void *pFound = pManager->FindType(&strName);

    if (pFound == TNULL) {
        m_pAnimatable = (AAnimatableObject *)pManager->CreateObjectFromModel(a_rString.m_pBuffer, (TINT)this, 0);
        if (m_pAnimatable == TNULL)
            return TFALSE;
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        m_oEventListener.Connect(&oModel.Get()->m_oEmitter8, this, ANTWorldEntityAnimated::ModelEventCallback, 0);
    } else {
        m_pAnimatable = pManager->CreateObjectFromType(pFound, (TINT)this, 0);
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        m_oEventListener.Connect(&oModel.Get()->m_oEmitter8, this, ANTWorldEntityAnimated::ModelEventCallback, 0);
    }

    m_iEntityId = a_iId;
    SetVisible(0);
    m_pAnimatable->GetModelRef()->SetCallback(ANTWorldEntity::UpdateAttachmentsCallback, this);
    m_oListener.Connect(&m_pAnimatable->m_oEventEmitter, this, AnimationEventCallback, 0);
    return TTRUE;
}

TBOOL AActor::AnimationEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return HandleAnimationEvents(a_pCaller, a_pOwner, a_pData);
}

TBOOL AActor::HandleAnimationEvents(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    AAnimationEventList *pData = (AAnimationEventList *)a_pData;
    TINT iCount = pData->Size();
    for (TINT i = 0; i < iCount; i++) {
        if (pData->m_aEvents[i].m_iKind == AAnimationEvent::BREAKPOINT)
            ((AActor *)a_pCaller)->OnHandBreakpoint((AAnimatableObject *)a_pOwner, (AAnimationBreakpointFrame *)pData->m_aEvents[i].m_pBreakpoint);
    }
    return TTRUE;
}

void AActor::OnHandBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpointFrame *a_pBreakpoint)
{
    TVector4 vPosition;
    TVector4 vDirection;
    // DEADLOCAL: 16 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector4 vUnused;
    TMatrix44 oMatrix;
    if (!a_pBreakpoint->IsExactly(&AAnimationBreakpointFrame::ms_oClass) ||
        a_pBreakpoint->m_strName.GetPtr() != g_strShoot.GetPtr())
        return;

    TINT iBone = m_pAnimatable->GetModelRef()->GetBone(TString8("c_r_hand"));
    m_pAnimatable->GetModelRef()->GetBoneMatrix(iBone, oMatrix);

    vPosition = oMatrix.GetTranslation();
    vDirection.Set(oMatrix.AsBasisVector3(BASISVECTOR_UP));
    vDirection.Normalise();
    vDirection.Multiply(ABossData::ms_pSingleton->m_pEffects->m_fVladShotSpeed);
    AProjectileVlad *pProjectile = (AProjectileVlad *)
        AProjectileManager::ms_pSingleton->Fire(0x13, vPosition, vDirection);
    if (pProjectile)
        pProjectile->SetActor(this);
}

void AActor::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iSound != -1)
        ASoundManager::ms_pSingleton->SetCuePosition(m_iSound, m_vTranslation, 0.0f);
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
}

void AActor::SetSoundPlaying(TINT a_iEnable, TINT a_iSound)
{
    if (a_iEnable == 1) {
        if (m_iSound == -1)
            m_iSound = ASoundManager::ms_pSingleton->PlayCue3D(
                a_iSound, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
    }
}
